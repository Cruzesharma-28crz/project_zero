#include "pace/AdaptiveController.h"
#include "pace/PolicyEvaluator.h"
#include "pace/SimulationScheduler.h"

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

const char* lodName(pace::VisualLOD lod) {
    switch (lod) {
        case pace::VisualLOD::Full: return "FULL";
        case pace::VisualLOD::Medium: return "MEDIUM";
        case pace::VisualLOD::Low: return "LOW";
        case pace::VisualLOD::Impostor: return "IMPOSTOR";
        case pace::VisualLOD::Hidden: return "HIDDEN";
    }
    return "UNKNOWN";
}

const char* tierName(pace::SimulationTier tier) {
    switch (tier) {
        case pace::SimulationTier::Critical: return "CRITICAL";
        case pace::SimulationTier::Active: return "ACTIVE";
        case pace::SimulationTier::Background: return "BACKGROUND";
        case pace::SimulationTier::Dormant: return "DORMANT";
    }
    return "UNKNOWN";
}

} // namespace

int main() {
    using namespace pace;

    PolicyEvaluator evaluator;
    AdaptiveController controller(33.33f);
    SimulationScheduler scheduler;

    std::vector<EntityView> scene = {
        {1,  4.0f,   0.32f, true,  false, true,  {1.0f, 1.0f, true,  true}},
        {2, 18.0f,   0.12f, true,  false, true,  {0.3f, 0.5f, false, false}},
        {3, 62.0f,   0.06f, true,  false, false, {0.1f, 0.2f, false, false}},
        {4, 145.0f,  0.012f,true,  false, false, {0.0f, 0.1f, false, false}},
        {5, 340.0f,  0.002f,true,  false, false, {0.0f, 0.0f, false, false}},
        {6, 30.0f,   0.08f, false, true,  false, {0.0f, 0.0f, false, false}}
    };

    std::cout << "PROJECT ZERO | PACE 0.1 policy demo\n";
    std::cout << "Target frame time: " << controller.targetFrameMs()
              << " ms (30 FPS target)\n\n";

    for (const auto& entity : scene) {
        const EntityPolicy policy =
            evaluator.evaluate(entity, controller.qualityScale());

        std::cout << "Entity " << entity.id
                  << " | LOD: " << std::setw(8) << lodName(policy.render.lod)
                  << " | Simulation: " << std::setw(10)
                  << tierName(policy.simulation.tier)
                  << " | AI: " << (policy.simulation.runAI ? "on" : "off")
                  << " | Detailed physics: "
                  << (policy.simulation.detailedPhysics ? "on" : "off")
                  << " | Collision proxy: "
                  << (policy.simulation.preserveCollisionProxy ? "on" : "off")
                  << '\n';
    }

    std::cout << "\nSimulating sustained CPU overload...\n";
    for (int i = 0; i < 100; ++i) {
        controller.submitSample({42.0f, 0.0f}); // GPU timer unavailable
    }
    std::cout << "Adaptive quality scale: "
              << std::fixed << std::setprecision(2)
              << controller.qualityScale() << '\n';

    SimulationPolicy background;
    background.tier = SimulationTier::Background;
    background.runAI = true;
    background.updateIntervalSeconds = 0.25f;

    int updates = 0;
    for (int frame = 0; frame < 60; ++frame) {
        if (scheduler.shouldUpdate(42, background, 1.0f / 60.0f)) {
            ++updates;
        }
    }
    std::cout << "Background entity updates over 1 second at 60 FPS: "
              << updates << " (expected about 4)\n";

    return 0;
}
