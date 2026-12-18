cmake_minimum_required(VERSION 3.20)
project(MajoranaLab VERSION 0.1.0 LANGUAGES CXX)

# Impostazione per compatibilità con CMake moderno e librerie vecchie
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MAJORANA_BUILD_TESTS    "Build unit tests"        ON)
option(MAJORANA_BUILD_HANDBOOK "Build graphical and terminal handbook" ON)
option(MAJORANA_BUILD_DEMOS    "Build demo simulations"  ON)

include(FetchContent)

add_subdirectory(core)

if(MAJORANA_BUILD_DEMOS)
    # Use the SFML 2 API on all distributions, including systems shipping SFML 3.
    FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 2.5.1
        GIT_SHALLOW TRUE
    )
    set(SFML_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_DOC OFF CACHE BOOL "" FORCE)
    set(SFML_INSTALL_PKGCONFIG_FILES OFF CACHE BOOL "" FORCE)
    set(SFML_BUILD_NETWORK OFF CACHE BOOL "Unused by the labs")
    set(SFML_BUILD_AUDIO OFF CACHE BOOL "Unused by the labs")
    FetchContent_MakeAvailable(SFML)

    file(GLOB_RECURSE asset_files CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/assets/*")
    add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/assets.stamp"
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/assets" "${CMAKE_CURRENT_BINARY_DIR}/assets"
        COMMAND ${CMAKE_COMMAND} -E touch "${CMAKE_CURRENT_BINARY_DIR}/assets.stamp"
        DEPENDS ${asset_files}
        VERBATIM
    )
    add_custom_target(majorana_assets DEPENDS "${CMAKE_CURRENT_BINARY_DIR}/assets.stamp")
    add_subdirectory(demos)
endif()

if(MAJORANA_BUILD_HANDBOOK)
    add_subdirectory(handbook)
endif()

if(MAJORANA_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
