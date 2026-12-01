cmake_minimum_required(VERSION 3.16)
project(ProjectZeroPACE VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(pace_core
    src/PolicyEvaluator.cpp
    src/AdaptiveController.cpp
    src/SimulationScheduler.cpp
)
target_include_directories(pace_core PUBLIC include)

if(MSVC)
    target_compile_options(pace_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(pace_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(pace_demo src/main.cpp)
target_link_libraries(pace_demo PRIVATE pace_core)

enable_testing()
add_executable(pace_tests tests/pace_tests.cpp)
target_link_libraries(pace_tests PRIVATE pace_core)
add_test(NAME pace_tests COMMAND pace_tests)
