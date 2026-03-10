find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(uam_demo main.cpp)
target_link_libraries(uam_demo PRIVATE sfml-graphics sfml-window sfml-system majorana_core)
target_include_directories(uam_demo PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_features(uam_demo PRIVATE cxx_std_20)
