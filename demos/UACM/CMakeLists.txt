find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(uacm_demo main.cpp)
target_link_libraries(uacm_demo PRIVATE sfml-graphics sfml-window sfml-system majorana_core)
target_include_directories(uacm_demo PRIVATE ${CMAKE_SOURCE_DIR})
target_compile_features(uacm_demo PRIVATE cxx_std_20)
