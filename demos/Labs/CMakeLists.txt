foreach(lab IN ITEMS orbits gas flow fields maxwell optics relativity duality schrodinger)
    majorana_demo(${lab}_demo ${lab}.cpp)
endforeach()
