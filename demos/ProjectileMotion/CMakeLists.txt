find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(projectile_demo main.cpp)

target_link_libraries(projectile_demo PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    majorana_core
)

target_include_directories(projectile_demo PRIVATE
    ${CMAKE_SOURCE_DIR}
)

target_compile_features(projectile_demo PRIVATE cxx_std_20)
