include(FetchContent)
FetchContent_Declare(
    ftxui
    GIT_REPOSITORY https://github.com/ArthurSonzogni/FTXUI
    GIT_TAG        v5.0.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(ftxui)

add_executable(majorana-handbook
    main.cpp
)

target_include_directories(majorana-handbook PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(majorana-handbook PRIVATE
    ftxui::screen
    ftxui::dom
    ftxui::component
)

target_compile_features(majorana-handbook PRIVATE cxx_std_20)
