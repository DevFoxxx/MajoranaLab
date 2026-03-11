cmake_minimum_required(VERSION 3.20)
project(MajoranaLab VERSION 0.1.0 LANGUAGES CXX)

# Impostazione per compatibilità con CMake moderno e librerie vecchie
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MAJORANA_BUILD_TESTS    "Build unit tests"        ON)
option(MAJORANA_BUILD_HANDBOOK "Build terminal handbook" ON)
option(MAJORANA_BUILD_DEMOS    "Build demo simulations"  ON)

include(FetchContent)

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.5.1
)

set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
set(SFML_INSTALL_PKGCONFIG_FILES OFF CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(SFML)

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

add_custom_command(OUTPUT "${CMAKE_BINARY_DIR}/assets"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            ${CMAKE_BINARY_DIR}/assets
    COMMENT "Copying assets into the build folder..."
)

add_custom_target(majorana_assets ALL DEPENDS "${CMAKE_BINARY_DIR}/assets")

if(MAJORANA_BUILD_DEMOS)
    add_dependencies(majorana_core majorana_assets) 
endif()