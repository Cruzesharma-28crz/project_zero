# Dependency management

PACE uses CMake FetchContent with pinned upstream tags. Dependencies are downloaded during the first configure and retained in the build directory's FetchContent cache. Do not copy third-party source into this repository.

Core: raylib, Dear ImGui docking, rlImGui, GLM, EnTT, pugixml, nlohmann/json and spdlog.

Asset importing: Assimp (enabled by default).

Optional physics: Bullet 3.25. Enable with `-DPACE_ENABLE_BULLET=ON`; it is kept optional because its build increases first-build time and memory use on low-end development machines.

Each upstream dependency retains its own licence and notices. PACE does not relicense third-party code.
