find_package(SFML 2.5 REQUIRED COMPONENTS graphics window system)

add_executable(inclined_plane_demo main.cpp)

target_include_directories(inclined_plane_demo PRIVATE
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(inclined_plane_demo PRIVATE
    sfml-graphics sfml-window sfml-system
    majorana_core
)

target_compile_features(inclined_plane_demo PRIVATE cxx_std_20)