#pragma once

#include <cstdint>

namespace pace {

enum class VisualLOD : std::uint8_t {
    Full = 0,
    Medium = 1,
    Low = 2,
    Impostor = 3,
    Hidden = 4
};

enum class SimulationTier : std::uint8_t {
    Critical,
    Active,
    Background,
    Dormant
};

enum class GraphicsPreset : std::uint8_t {
    Low,
    Balanced,
    High
};

struct EntityImportance {
    float gameplay = 0.0f;       // 0..1
    float visual = 0.0f;         // 0..1
    bool missionCritical = false;
    bool playerRelated = false;
};

struct EntityView {
    std::uint32_t id = 0;
    float distanceMeters = 0.0f;
    float projectedScreenFraction = 0.0f; // 0..1 of viewport area
    bool inView = true;
    bool occluded = false;
    bool collisionRelevant = false;
    EntityImportance importance;
};

struct RenderPolicy {
    VisualLOD lod = VisualLOD::Full;
    bool render = true;
    bool castShadows = true;
    float textureScale = 1.0f;
};

struct SimulationPolicy {
    SimulationTier tier = SimulationTier::Active;
    bool runAI = true;
    bool detailedPhysics = true;
    bool preserveCollisionProxy = false;
    float updateIntervalSeconds = 1.0f / 30.0f;
};

struct EntityPolicy {
    RenderPolicy render;
    SimulationPolicy simulation;
};

struct PerformanceSample {
    float cpuFrameMs = 0.0f;
    float gpuFrameMs = 0.0f; // 0 means unavailable
};

} // namespace pace
