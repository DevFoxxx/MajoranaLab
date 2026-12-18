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
