# Compile every experiment once. The handbook dispatches to these same pages,
# and the small standalone launchers retain the original executable paths.
add_library(majorana_pages STATIC Standalone.cpp)
target_include_directories(majorana_pages PUBLIC ${PROJECT_SOURCE_DIR} ${CMAKE_CURRENT_BINARY_DIR})
target_link_libraries(majorana_pages PUBLIC majorana_core sfml-graphics sfml-window sfml-system)
add_dependencies(majorana_pages majorana_assets)

function(majorana_demo name source)
    target_sources(majorana_pages PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/${source}")
    add_executable(${name} "${PROJECT_SOURCE_DIR}/demos/Entry.cpp")
    target_compile_definitions(${name} PRIVATE MAJORANA_PAGE=run_${name})
    target_link_libraries(${name} PRIVATE majorana_pages)
    set_property(TARGET majorana_pages APPEND_STRING PROPERTY PAGE_LIST "MAJORANA_DEMO(${name})\n")
endfunction()

add_subdirectory(ProjectileMotion)
add_subdirectory(UAM)
add_subdirectory(UniformCircularMotion)
add_subdirectory(UACM)
add_subdirectory(InclinedPlane)
add_subdirectory(NewtonsCradle)
add_subdirectory(SpringOscillator)
add_subdirectory(WorkEnergy)
add_subdirectory(Labs)

file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/Pages.inc"
    CONTENT "$<TARGET_PROPERTY:majorana_pages,PAGE_LIST>")
