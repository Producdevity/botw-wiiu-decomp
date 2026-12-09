find_package(ZLIB REQUIRED)

add_library(botw_oracle_core STATIC
    rpx_loader.cpp
    guest_arena.cpp
    ppc_vm.cpp
)
target_include_directories(botw_oracle_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}/include
)
target_link_libraries(botw_oracle_core PUBLIC ZLIB::ZLIB)

add_executable(diff_runner diff_runner.cpp)
target_link_libraries(diff_runner PRIVATE botw_oracle_core ${CMAKE_DL_LIBS})

add_executable(test_oracle test_oracle.cpp)
target_link_libraries(test_oracle PRIVATE botw_oracle_core botw_runtime)
add_test(NAME oracle_unit_tests COMMAND test_oracle)
