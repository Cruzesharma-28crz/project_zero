# PACE Engine architecture

PACE is a hybrid engine: custom editor, project system, scene serialization and performance policy built around established libraries.

## Layers

1. **Editor:** project manager, hierarchy, inspector, scene viewport, asset browser, console and build controls.
2. **Engine runtime:** application lifecycle, scene graph, ECS, input, rendering, assets, physics, animation and audio.
3. **PACE performance systems:** adaptive quality, simulation tiers, visibility and world streaming.
4. **Third-party technology:** raylib, Dear ImGui, GLM, EnTT, Assimp, pugixml, JSON, spdlog and optional Bullet.
5. **Platform:** initially Windows x64; other platforms only after the Windows editor/runtime is stable.

## Repository boundary

This repository is engine-only. Game-specific missions, characters, dialogue, maps and assets belong in independent PACE game projects. No game story or game content should be added to the engine.

## Design principles

- Keep the editor and game runtime separate.
- Use C++17 and CMake.
- Keep dependencies version-pinned and cached by CMake FetchContent.
- Make expensive rendering and simulation features configurable.
- Preserve low-end hardware support through LOD, culling, batching, chunk streaming and adaptive quality.
- Avoid promising features until they are implemented and tested.

## Rendering

raylib is the initial rendering/window/input layer. The first editor draws a 3D scene and overlays dockable ImGui panels. A dedicated render-texture viewport and gizmo system are planned next. Do not assume modern GPU features; query capabilities and keep a conservative fallback path.

## Data

Project metadata is JSON. Scene serialization is JSON in the initial milestone; pugixml remains available for XML-based configuration and asset descriptors. GLM is the engine math convention; raymath is used at the raylib boundary.
