add_executable(newtons_cradle_demo main.cpp)

target_include_directories(newtons_cradle_demo PRIVATE
    ${CMAKE_SOURCE_DIR}
)

target_link_libraries(newtons_cradle_demo PRIVATE
    sfml-graphics sfml-window sfml-system
    majorana_core
)

target_compile_features(newtons_cradle_demo PRIVATE cxx_std_20)