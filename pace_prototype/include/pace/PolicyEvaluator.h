#pragma once

#include "pace/Types.h"

namespace pace {

class PolicyEvaluator {
public:
    EntityPolicy evaluate(const EntityView& entity,
                          float qualityScale = 1.0f) const;

private:
    VisualLOD chooseLOD(const EntityView& entity,
                        float qualityScale) const;
    SimulationTier chooseSimulationTier(
        const EntityView& entity) const;
};

} // namespace pace
