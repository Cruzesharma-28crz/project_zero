#include "pace/AdaptiveController.h"

#include <algorithm>

namespace pace {

AdaptiveController::AdaptiveController(float targetFrameMs)
    : targetFrameMs_(std::max(1.0f, targetFrameMs)) {
    setPreset(GraphicsPreset::Balanced);
}

void AdaptiveController::setPreset(GraphicsPreset preset) {
    switch (preset) {
        case GraphicsPreset::Low:      presetCeiling_ = 0.60f; break;
        case GraphicsPreset::Balanced: presetCeiling_ = 0.82f; break;
        case GraphicsPreset::High:     presetCeiling_ = 1.00f; break;
    }
    if (!adaptiveEnabled_) {
        qualityScale_ = presetCeiling_;
    } else {
        qualityScale_ = std::min(qualityScale_, presetCeiling_);
        if (qualityScale_ < 0.35f) qualityScale_ = 0.35f;
    }
}

void AdaptiveController::setAdaptiveEnabled(bool enabled) {
    adaptiveEnabled_ = enabled;
    overloadSamples_ = 0;
    headroomSamples_ = 0;
    if (!enabled) {
        qualityScale_ = presetCeiling_;
    }
}

void AdaptiveController::submitSample(const PerformanceSample& sample) {
    constexpr float alpha = 0.15f;

    if (sample.cpuFrameMs > 0.0f) {
        cpuEmaMs_ = hasCpuSample_
            ? alpha * sample.cpuFrameMs + (1.0f - alpha) * cpuEmaMs_
            : sample.cpuFrameMs;
        hasCpuSample_ = true;
    }

    if (sample.gpuFrameMs > 0.0f) {
        gpuEmaMs_ = hasGpuSample_
            ? alpha * sample.gpuFrameMs + (1.0f - alpha) * gpuEmaMs_
            : sample.gpuFrameMs;
        hasGpuSample_ = true;
    }

    if (!adaptiveEnabled_ || !hasCpuSample_) {
        return;
    }

    // Use the slower measured side when GPU timing is available.
    const float measuredMs = hasGpuSample_
        ? std::max(cpuEmaMs_, gpuEmaMs_)
        : cpuEmaMs_;

    // Hysteresis: require sustained overload/headroom before changing quality.
    if (measuredMs > targetFrameMs_ * 1.08f) {
        ++overloadSamples_;
        headroomSamples_ = 0;
    } else if (measuredMs < targetFrameMs_ * 0.82f) {
        ++headroomSamples_;
        overloadSamples_ = 0;
    } else {
        overloadSamples_ = 0;
        headroomSamples_ = 0;
    }

    if (overloadSamples_ >= 8) {
        qualityScale_ = std::max(0.35f, qualityScale_ - 0.05f);
        overloadSamples_ = 0;
    } else if (headroomSamples_ >= 30) {
        qualityScale_ = std::min(presetCeiling_, qualityScale_ + 0.025f);
        headroomSamples_ = 0;
    }
}

} // namespace pace
