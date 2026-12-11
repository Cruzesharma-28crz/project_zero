cmake_minimum_required(VERSION 3.21)
project(PACE_ENGINE VERSION 0.1.0 LANGUAGES C CXX)

include(FetchContent)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(FETCHCONTENT_QUIET OFF)

option(PACE_BUILD_EDITOR "Build the PACE visual editor" ON)
option(PACE_BUILD_TESTS "Build PACE tests" ON)
option(PACE_ENABLE_ASSIMP "Build Assimp model importing support" ON)
option(PACE_ENABLE_BULLET "Fetch and build Bullet 3D physics" OFF)
option(PACE_BUILD_DEMOS "Build engine samples" ON)

set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_TESTING OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(SPDLOG_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(SPDLOG_INSTALL OFF CACHE BOOL "" FORCE)
set(RAYLIB_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(RAYLIB_BUILD_GAMES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(raylib GIT_REPOSITORY https://github.com/raysan5/raylib.git GIT_TAG 5.5 GIT_SHALLOW TRUE)
FetchContent_Declare(glm GIT_REPOSITORY https://github.com/g-truc/glm.git GIT_TAG 1.0.1 GIT_SHALLOW TRUE)
FetchContent_Declare(entt GIT_REPOSITORY https://github.com/skypjack/entt.git GIT_TAG v3.13.2 GIT_SHALLOW TRUE)
FetchContent_Declare(pugixml GIT_REPOSITORY https://github.com/zeux/pugixml.git GIT_TAG v1.14 GIT_SHALLOW TRUE)
FetchContent_Declare(json GIT_REPOSITORY https://github.com/nlohmann/json.git GIT_TAG v3.11.3 GIT_SHALLOW TRUE)
FetchContent_Declare(spdlog GIT_REPOSITORY https://github.com/gabime/spdlog.git GIT_TAG v1.14.1 GIT_SHALLOW TRUE)
FetchContent_Declare(imgui GIT_REPOSITORY https://github.com/ocornut/imgui.git GIT_TAG a3ba4366f29501e47f6e8096c244179eb66ff317)
FetchContent_Declare(rlimgui GIT_REPOSITORY https://github.com/raylib-extras/rlImGui.git GIT_TAG 5c17e70e98ae9f50ca94bdcad0e3b3536b46a203)

FetchContent_MakeAvailable(raylib glm entt pugixml json spdlog)
FetchContent_GetProperties(imgui)
if(NOT imgui_POPULATED)
  FetchContent_Populate(imgui)
endif()
FetchContent_GetProperties(rlimgui)
if(NOT rlimgui_POPULATED)
  FetchContent_Populate(rlimgui)
endif()

add_library(pace_imgui STATIC
  ${imgui_SOURCE_DIR}/imgui.cpp
  ${imgui_SOURCE_DIR}/imgui_draw.cpp
  ${imgui_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_SOURCE_DIR}/imgui_widgets.cpp
  ${rlimgui_SOURCE_DIR}/rlImGui.cpp
)
target_include_directories(pace_imgui PUBLIC ${imgui_SOURCE_DIR} ${rlimgui_SOURCE_DIR})
target_link_libraries(pace_imgui PUBLIC raylib)

if(PACE_ENABLE_ASSIMP)
  FetchContent_Declare(assimp GIT_REPOSITORY https://github.com/assimp/assimp.git GIT_TAG v5.4.3 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(assimp)
endif()

if(PACE_ENABLE_BULLET)
  set(USE_DOUBLE_PRECISION OFF CACHE BOOL "" FORCE)
  set(BUILD_BULLET2_DEMOS OFF CACHE BOOL "" FORCE)
  set(BUILD_BULLET3 OFF CACHE BOOL "" FORCE)
  set(BUILD_CPU_DEMOS OFF CACHE BOOL "" FORCE)
  set(BUILD_OPENGL3_DEMOS OFF CACHE BOOL "" FORCE)
  set(BUILD_UNIT_TESTS OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(bullet GIT_REPOSITORY https://github.com/bulletphysics/bullet3.git GIT_TAG 3.25 GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(bullet)
endif()

add_library(pace_engine
  engine/pace/PolicyEvaluator.cpp
  engine/pace/AdaptiveController.cpp
  engine/pace/SimulationScheduler.cpp
  engine/world/ChunkManager.cpp
)
target_include_directories(pace_engine PUBLIC engine)
target_link_libraries(pace_engine PUBLIC glm::glm EnTT::EnTT pugixml::pugixml nlohmann_json::nlohmann_json spdlog::spdlog)
if(PACE_ENABLE_ASSIMP)
  target_link_libraries(pace_engine PUBLIC assimp::assimp)
  target_compile_definitions(pace_engine PUBLIC PACE_HAS_ASSIMP=1)
endif()
if(PACE_ENABLE_BULLET)
  target_link_libraries(pace_engine PUBLIC BulletDynamics BulletCollision LinearMath)
  target_compile_definitions(pace_engine PUBLIC PACE_HAS_BULLET=1)
endif()

if(PACE_BUILD_EDITOR)
  add_executable(PACE Editor/main.cpp Editor/EditorApplication.cpp)
  target_include_directories(PACE PRIVATE Editor)
  target_link_libraries(PACE PRIVATE pace_engine raylib pace_imgui)
  target_compile_definitions(PACE PRIVATE PACE_ENGINE_VERSION="${PROJECT_VERSION}")
  if(MSVC)
    target_compile_options(PACE PRIVATE /W4 /permissive-)
  else()
    target_compile_options(PACE PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endif()

if(PACE_BUILD_DEMOS)
  add_executable(pace_foundation_demo Tools/foundation_demo.cpp)
  target_link_libraries(pace_foundation_demo PRIVATE pace_engine)
endif()

if(PACE_BUILD_TESTS)
  enable_testing()
  add_executable(pace_tests tests/pace_tests.cpp)
  target_link_libraries(pace_tests PRIVATE pace_engine)
  add_test(NAME pace_tests COMMAND pace_tests)
endif()
