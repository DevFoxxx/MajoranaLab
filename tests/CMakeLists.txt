include(FetchContent)
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
    GIT_SHALLOW    TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

macro(majorana_add_test TARGET_NAME SOURCE_FILE)
    add_executable(${TARGET_NAME} ${SOURCE_FILE})
    target_link_libraries(${TARGET_NAME} PRIVATE
        GTest::gtest_main
        majorana_core
    )
    target_include_directories(${TARGET_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}
    )
    add_test(NAME ${TARGET_NAME} COMMAND ${TARGET_NAME})
endmacro()

majorana_add_test(test_PlaneMotion test_PlaneMotion.cpp)

majorana_add_test(test_Dynamics test_Dynamics.cpp)
majorana_add_test(test_Labs test_Labs.cpp)
majorana_add_test(test_Light test_Light.cpp)
majorana_add_test(test_Modern test_Modern.cpp)
majorana_add_test(test_Experiments test_Experiments.cpp)

if(MAJORANA_BUILD_DEMOS)
    majorana_add_test(test_Playback test_Playback.cpp)
    target_link_libraries(test_Playback PRIVATE sfml-graphics sfml-window sfml-system)
endif()

if(MAJORANA_BUILD_HANDBOOK)
    add_test(NAME handbook_search COMMAND majorana-handbook search SCHRODINGER)
    set_tests_properties(handbook_search PROPERTIES PASS_REGULAR_EXPRESSION "schrodinger")
    add_test(NAME handbook_unknown_topic COMMAND majorana-handbook show missing_topic)
    set_tests_properties(handbook_unknown_topic PROPERTIES WILL_FAIL TRUE TIMEOUT 5)
endif()
