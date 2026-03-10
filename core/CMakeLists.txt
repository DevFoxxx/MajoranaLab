add_library(majorana_core INTERFACE)

target_include_directories(majorana_core INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)

target_compile_features(majorana_core INTERFACE cxx_std_20)
