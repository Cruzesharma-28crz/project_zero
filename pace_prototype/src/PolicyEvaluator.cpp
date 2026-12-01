#include "pace/PolicyEvaluator.h"

#include <algorithm>

namespace pace {

VisualLOD PolicyEvaluator::chooseLOD(const EntityView& entity,
                                     float qualityScale) const {
    if (!entity.inView || entity.occluded) {
        return VisualLOD::Hidden;
    }

    const float quality = std::clamp(qualityScale, 0.35f, 1.0f);
    const float distance = std::max(0.0f, entity.distanceMeters);
    const float screen = std::clamp(entity.projectedScreenFraction, 0.0f, 1.0f);

    // Mission/player-important objects retain detail longer.
    const float importanceBonus =
        (entity.importance.missionCritical ? 35.0f : 0.0f) +
        (entity.importance.playerRelated ? 25.0f : 0.0f) +
        std::clamp(entity.importance.visual, 0.0f, 1.0f) * 20.0f;

    const float adjustedDistance = std::max(0.0f, distance - importanceBonus);

    // Screen coverage prevents large distant landmarks becoming tiny impostors.
    if (adjustedDistance <= 12.0f * quality || screen >= 0.28f) {
        return VisualLOD::Full;
    }
    if (adjustedDistance <= 35.0f * quality || screen >= 0.10f) {
        return VisualLOD::Medium;
    }
    if (adjustedDistance <= 100.0f * quality || screen >= 0.025f) {
        return VisualLOD::Low;
    }
    return VisualLOD::Impostor;
}

SimulationTier PolicyEvaluator::chooseSimulationTier(
    const EntityView& entity) const {
    if (entity.importance.missionCritical ||
        entity.importance.playerRelated) {
        return SimulationTier::Critical;
    }

    if (entity.distanceMeters <= 22.0f) {
        return SimulationTier::Critical;
    }
    if (entity.distanceMeters <= 85.0f) {
        return SimulationTier::Active;
    }
    if (entity.distanceMeters <= 260.0f) {
        return SimulationTier::Background;
    }
    return SimulationTier::Dormant;
}

EntityPolicy PolicyEvaluator::evaluate(const EntityView& entity,
                                      float qualityScale) const {
    EntityPolicy policy;
    policy.render.lod = chooseLOD(entity, qualityScale);
    policy.render.render = policy.render.lod != VisualLOD::Hidden;

    policy.render.castShadows =
        policy.render.render &&
        policy.render.lod <= VisualLOD::Medium;

    switch (policy.render.lod) {
        case VisualLOD::Full:     policy.render.textureScale = 1.0f; break;
        case VisualLOD::Medium:   policy.render.textureScale = 0.75f; break;
        case VisualLOD::Low:      policy.render.textureScale = 0.5f; break;
        case VisualLOD::Impostor: policy.render.textureScale = 0.25f; break;
        case VisualLOD::Hidden:   policy.render.textureScale = 0.0f; break;
    }

    policy.simulation.tier = chooseSimulationTier(entity);

    switch (policy.simulation.tier) {
        case SimulationTier::Critical:
            policy.simulation.runAI = true;
            policy.simulation.detailedPhysics = true;
            policy.simulation.updateIntervalSeconds = 1.0f / 60.0f;
            break;
        case SimulationTier::Active:
            policy.simulation.runAI = true;
            policy.simulation.detailedPhysics = true;
            policy.simulation.updateIntervalSeconds = 1.0f / 30.0f;
            break;
        case SimulationTier::Background:
            policy.simulation.runAI = true;
            policy.simulation.detailedPhysics = false;
            policy.simulation.updateIntervalSeconds = 0.25f;
            break;
        case SimulationTier::Dormant:
            policy.simulation.runAI = false;
            policy.simulation.detailedPhysics = false;
            policy.simulation.updateIntervalSeconds = 1.0f;
            break;
    }

    // Keep a cheap collision proxy for entities that can still affect gameplay.
    policy.simulation.preserveCollisionProxy = entity.collisionRelevant;
    return policy;
}

} // namespace pace
