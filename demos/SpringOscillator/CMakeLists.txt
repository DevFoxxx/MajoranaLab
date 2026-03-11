find_package(SFML 2.5 REQUIRED COMPONENTS graphics window system)

add_executable(spring_oscillator_demo main.cpp)

target_include_directories(spring_oscillator_demo PRIVATE
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(spring_oscillator_demo PRIVATE
    sfml-graphics sfml-window sfml-system
    majorana_core
)

target_compile_features(spring_oscillator_demo PRIVATE cxx_std_20)