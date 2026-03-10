cmake_minimum_required(VERSION 3.20)
project(MajoranaLab VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MAJORANA_BUILD_TESTS    "Build unit tests"        ON)
option(MAJORANA_BUILD_HANDBOOK "Build terminal handbook" ON)
option(MAJORANA_BUILD_DEMOS    "Build demo simulations"  ON)

add_subdirectory(core)

if(MAJORANA_BUILD_HANDBOOK)
    add_subdirectory(handbook)
endif()

if(MAJORANA_BUILD_DEMOS)
    add_subdirectory(demos)
endif()

if(MAJORANA_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
