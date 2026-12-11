#include "pace/AdaptiveController.h"
#include "pace/PolicyEvaluator.h"
#include "pace/SimulationScheduler.h"

#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    using namespace pace;

    PolicyEvaluator evaluator;

    EntityView nearEntity;
    nearEntity.id = 1;
    nearEntity.distanceMeters = 5.0f;
    nearEntity.projectedScreenFraction = 0.2f;
    nearEntity.importance.playerRelated = true;

    const EntityPolicy nearPolicy = evaluator.evaluate(nearEntity);
    assert(nearPolicy.render.lod == VisualLOD::Full);
    assert(nearPolicy.simulation.tier == SimulationTier::Critical);
    assert(nearPolicy.simulation.detailedPhysics);

    EntityView farEntity;
    farEntity.id = 2;
    farEntity.distanceMeters = 400.0f;
    farEntity.projectedScreenFraction = 0.001f;

    const EntityPolicy farPolicy = evaluator.evaluate(farEntity);
    assert(farPolicy.render.lod == VisualLOD::Impostor);
    assert(farPolicy.simulation.tier == SimulationTier::Dormant);
    assert(!farPolicy.simulation.runAI);

    EntityView hiddenEntity;
    hiddenEntity.id = 3;
    hiddenEntity.distanceMeters = 20.0f;
    hiddenEntity.inView = false;
    const EntityPolicy hiddenPolicy = evaluator.evaluate(hiddenEntity);
    assert(hiddenPolicy.render.lod == VisualLOD::Hidden);
    assert(!hiddenPolicy.render.render);

    EntityView landmark;
    landmark.id = 4;
    landmark.distanceMeters = 250.0f;
    landmark.projectedScreenFraction = 0.35f;
    assert(evaluator.evaluate(landmark).render.lod == VisualLOD::Full);

    AdaptiveController controller(33.33f);
    const float initialQuality = controller.qualityScale();
    for (int i = 0; i < 100; ++i) {
        controller.submitSample({50.0f, 0.0f});
    }
    assert(controller.qualityScale() < initialQuality);

    controller.setAdaptiveEnabled(false);
    const float lockedQuality = controller.qualityScale();
    for (int i = 0; i < 100; ++i) {
        controller.submitSample({60.0f, 0.0f});
    }
    assert(std::fabs(controller.qualityScale() - lockedQuality) < 0.0001f);

    SimulationScheduler scheduler;
    SimulationPolicy background;
    background.tier = SimulationTier::Background;
    background.runAI = true;
    background.updateIntervalSeconds = 0.25f;

    int updates = 0;
    for (int i = 0; i < 60; ++i) {
        if (scheduler.shouldUpdate(99, background, 1.0f / 60.0f)) {
            ++updates;
        }
    }
    assert(updates >= 3 && updates <= 5);

    std::cout << "All PACE tests passed.\n";
    return 0;
}
