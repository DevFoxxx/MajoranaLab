foreach(lab IN ITEMS orbits gas flow)
    add_executable(${lab}_demo ${lab}.cpp)
    target_link_libraries(${lab}_demo PRIVATE majorana_core sfml-graphics sfml-window sfml-system)
endforeach()
