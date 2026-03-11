add_executable(work_energy_demo main.cpp)

target_include_directories(work_energy_demo PRIVATE
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(work_energy_demo PRIVATE
    sfml-graphics sfml-window sfml-system
    majorana_core
)

target_compile_features(work_energy_demo PRIVATE cxx_std_20)