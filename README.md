# PACE ENGINE

**PACE (Performance-Adaptive Creation Engine)** is a C++17 game-engine and editor project. Its first target is Windows x64, with a low-end integrated-graphics baseline and a balanced quality/performance profile.

The repository contains engine technology only. Games created with PACE live in separate project directories or repositories. **UNDER THE SYNDICATE** will be one such project.

## Current milestone: 0.1.0

The first editor foundation includes:
- A Windows desktop editor application named `PACE.exe`.
- raylib 3D scene rendering and free-camera navigation.
- Dear ImGui docking interface.
- Hierarchy with add/delete/select object actions.
- Inspector with editable name and transforms.
- Project manager that creates independent project folders.
- JSON scene save/load.
- Console/status panel and Play/Pause/Stop preview controls.
- Preserved PACE adaptive-quality, simulation-scheduler and world-chunk foundation.
- CMake dependency fetching and local dependency caching.

This is an initial editor foundation, not yet a complete production engine. Runtime game scripting, real physics integration, animation editing, material authoring, robust asset import UI, packaging and debugger integration are later milestones.

## Requirements

- Windows 10/11 x64
- CMake 3.21+
- Visual Studio 2022 with Desktop development with C++ (recommended), or a compatible C++17 toolchain
- Git
- Internet access for the first dependency download
- 8 GB RAM recommended for development; dependency compilation can take time

## Build on Windows (PowerShell)

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DPACE_BUILD_EDITOR=ON -DPACE_BUILD_TESTS=ON
cmake --build build --config Release --target PACE
.uild\Release\PACE.exe
```

For Ninja + MinGW-w64, install CMake, Ninja and a current MinGW-w64 toolchain, then run:

```powershell
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target PACE
.\build\PACE.exe
```

The first configure/build fetches pinned libraries and stores them in CMake's build cache. Subsequent builds reuse them. An internet connection is required for the initial fetch.

## Dependencies

| Library | Role |
|---|---|
| raylib 5.5 | Window, input, 3D rendering, audio foundation |
| Dear ImGui docking | Editor interface |
| rlImGui 3.0 | raylib/ImGui bridge |
| GLM 1.0.1 | Mathematics |
| EnTT 3.13.2 | Entity-component system |
| pugixml 1.14 | XML scene/configuration parsing |
| nlohmann/json 3.11.3 | Project and scene serialization |
| spdlog 1.14.1 | Logging |
| Assimp 5.4.3 | 3D asset importing (enabled by default) |
| Bullet 3.25 | Optional 3D physics module (`-DPACE_ENABLE_BULLET=ON`) |

Dependencies are fetched from their upstream repositories at pinned tags. Their respective licences remain applicable; see `Dependencies/README.md`.

## Project layout

- `engine/pace/`: adaptive quality and simulation scheduling policies.
- `engine/world/`: world chunk lifecycle and visibility foundation.
- `Editor/`: desktop editor.
- `Tools/`: small engine diagnostics and samples.
- `tests/`: engine foundation tests.
- `docs/`: architecture and development documentation.

## Performance target

The initial hardware baseline is an Intel Core i3-M 370-class CPU, 8 GB RAM and integrated graphics. The first practical target is a stable 30 FPS in a modest editor scene, to be measured on the actual machine. The editor starts with a modest viewport resolution and simple geometry; advanced effects must be optional and adaptive.

## Roadmap

1. Editor foundation and dependency bootstrap.
2. Dedicated docked scene viewport with render textures and transform gizmos.
3. Scene graph, entity/component inspector and undo/redo.
4. Asset browser and Assimp model import pipeline.
5. Materials, textures, lighting and animation tools.
6. Physics integration and gameplay scripting modules.
7. Runtime player and project build/export pipeline.
8. Standalone executable and portable-folder packaging.
9. Profile and tune on the target low-end PC.

## Licence

PACE-specific source is provided under the MIT License. Third-party dependencies retain their own licences.
