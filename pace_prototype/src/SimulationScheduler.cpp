#include "pace/SimulationScheduler.h"

#include <algorithm>

namespace pace {

bool SimulationScheduler::shouldUpdate(std::uint32_t entityId,
                                       const SimulationPolicy& policy,
                                       float deltaSeconds) {
    if (policy.tier == SimulationTier::Dormant && !policy.runAI) {
        return false;
    }

    float& accumulated = accumulatedTime_[entityId];
    accumulated += std::max(0.0f, deltaSeconds);

    const float interval = std::max(0.001f, policy.updateIntervalSeconds);
    if (accumulated + 0.000001f < interval) {
        return false;
    }

    // Preserve remainder to avoid long-term schedule drift.
    accumulated -= interval;
    if (accumulated > interval * 4.0f) {
        accumulated = interval;
    }
    return true;
}

void SimulationScheduler::forget(std::uint32_t entityId) {
    accumulatedTime_.erase(entityId);
}

void SimulationScheduler::clear() {
    accumulatedTime_.clear();
}

} // namespace pace
