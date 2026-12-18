foreach(lab IN ITEMS orbits gas flow fields maxwell optics relativity duality schrodinger
                     young foucault rutherford stern_gerlach)
    majorana_demo(${lab}_demo ${lab}.cpp)
endforeach()
