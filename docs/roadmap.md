# PACE Engine roadmap

## 0.1 Editor foundation
- [x] Preserve adaptive-quality and simulation-policy foundation.
- [x] Establish CMake dependency bootstrap.
- [x] Create initial raylib + ImGui editor.
- [x] Basic hierarchy, inspector and project folder creation.
- [x] JSON scene save/load.
- [ ] Validate Windows build on target machine.

## 0.2 Scene editing
- Dedicated docked scene viewport using render textures.
- Selection/picking and transform gizmos.
- Entity/component architecture backed by EnTT.
- Undo/redo and keyboard shortcuts.
- Project open/recent-project workflow.

## 0.3 Asset pipeline
- Assimp model import.
- Texture/material management.
- Asset metadata and import settings.
- Asset browser thumbnails and drag/drop.

## 0.4 Runtime
- Runtime/editor separation.
- C++ gameplay module interface.
- Input mapping and camera/controller templates.
- Physics integration (Bullet optional).
- Animation and audio systems.

## 0.5 Packaging
- Windows standalone executable export.
- Portable folder export.
- Runtime and asset packaging.
- Build profiles and diagnostics.

## Quality gates
Every milestone must compile on Windows x64, pass automated tests and be profiled on the target i3/8 GB integrated-graphics machine before being considered complete.
