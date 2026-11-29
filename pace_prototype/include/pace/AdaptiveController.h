#pragma once

#include "pace/Types.h"

namespace pace {

class AdaptiveController {
public:
    explicit AdaptiveController(float targetFrameMs = 33.33f);

    void setPreset(GraphicsPreset preset);
    void setAdaptiveEnabled(bool enabled);
    void submitSample(const PerformanceSample& sample);

    float qualityScale() const { return qualityScale_; }
    float targetFrameMs() const { return targetFrameMs_; }
    bool adaptiveEnabled() const { return adaptiveEnabled_; }

private:
    float targetFrameMs_;
    float qualityScale_ = 0.80f;
    float presetCeiling_ = 0.80f;
    float cpuEmaMs_ = 0.0f;
    float gpuEmaMs_ = 0.0f;
    bool hasCpuSample_ = false;
    bool hasGpuSample_ = false;
    bool adaptiveEnabled_ = true;
    unsigned overloadSamples_ = 0;
    unsigned headroomSamples_ = 0;
};

} // namespace pace
