# Project Zero PACE Prototype 0.1

PACE means **Project Zero Adaptive Computation Engine**. This is an isolated,
dependency-free C++17 prototype of the policy layer discussed for Project Zero.

It does not replace the existing Python/Pygame game and does not yet render 3D.
It tests the decisions that a future renderer, physics system and NPC system
will consume.

## Implemented

- Distance + projected-screen-size LOD classification.
- Visibility and occlusion decisions.
- Gameplay/mission importance bonuses for visual detail.
- Critical, active, background and dormant simulation tiers.
- Separate detailed-physics and collision-proxy policy flags.
- Hybrid quality controller with Low/Balanced/High preset ceilings.
- CPU/GPU frame-time EMA, overload hysteresis and gradual recovery.
- Per-entity update scheduler.
- Console demo and automated assertions.

## Build

Requirements: CMake 3.16+ and a C++17 compiler.

From this directory:

```sh
cmake -S . -B build
cmake --build build --config Release
```

Run the demo:

- Windows: `build\\Release\\pace_demo.exe` (Visual Studio generator)
- Ninja/MinGW/Linux: `build/pace_demo`

Run tests:

```sh
ctest --test-dir build --output-on-failure
```

## Design notes

- The 30 FPS target is 33.33 ms per frame.
- GPU timing is optional. A zero GPU time means unavailable.
- Adaptive changes require sustained overload/headroom to avoid quality flicker.
- Presets set the maximum quality ceiling; adaptive mode can lower quality
  below that ceiling and recover gradually.
- Dormant entities retain their authoritative state outside this scheduler.
- Collision proxies are a separate policy from detailed physics. A future
  physics integration must preserve gameplay-critical collision behaviour.
- LOD thresholds are starting values for experiments, not final art-direction
  settings. They should eventually be calibrated using projected pixel size,
  asset-specific bounds and real frame-time measurements.

## Not implemented yet

- OpenGL renderer integration.
- Actual mesh LOD loading/cross-fades.
- Occlusion query implementation.
- Physics engine integration.
- NPC/world streaming integration.
- Real GPU timer queries and hardware benchmarks.

PACE currently produces policies; engine subsystems will execute them in
later milestones.
