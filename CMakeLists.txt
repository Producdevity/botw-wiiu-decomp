cmake_minimum_required(VERSION 3.22)
project(botw_wiiu_decomp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(BOTW_NATIVE_LAYOUT "Build with native 64-bit little-endian layouts instead of Wii U 32-bit big-endian guest layout" OFF)
option(BOTW_BUILD_ORACLE "Build the Espresso PPC32 differential verification oracle" ON)

add_library(botw_runtime STATIC src/runtime/botw_abi.cpp)
set_target_properties(botw_runtime PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(botw_runtime PUBLIC ${PROJECT_SOURCE_DIR}/include)
if(BOTW_NATIVE_LAYOUT)
    target_compile_definitions(botw_runtime PUBLIC BOTW_NATIVE_LAYOUT=1)
else()
    target_compile_definitions(botw_runtime PUBLIC BOTW_NATIVE_LAYOUT=0)
endif()

# Decompiled engine & game sources (compiled into a shared verification/drop-in module in guest layout,
# and into a static portable library in native layout).
file(GLOB_RECURSE BOTW_DECOMP_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/lib/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/KingSystem/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Game/*.cpp"
)

add_library(botw_decomp_objs OBJECT ${BOTW_DECOMP_SOURCES})
set_target_properties(botw_decomp_objs PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(botw_decomp_objs PUBLIC
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/lib/sead/include
    ${PROJECT_SOURCE_DIR}/lib/agl/include
    ${PROJECT_SOURCE_DIR}/lib/gsys/include
    ${PROJECT_SOURCE_DIR}/lib/EventFlow/include
    ${PROJECT_SOURCE_DIR}/lib/xlink2/include
    ${PROJECT_SOURCE_DIR}/lib/hkStubs/include
    ${PROJECT_SOURCE_DIR}/src
)
target_link_libraries(botw_decomp_objs PUBLIC botw_runtime)
target_compile_options(botw_decomp_objs PRIVATE
    -Wall -Wextra -Wold-style-cast -Wno-unused-parameter -fno-strict-aliasing
)

if(NOT BOTW_NATIVE_LAYOUT)
    add_library(botw_decomp SHARED $<TARGET_OBJECTS:botw_decomp_objs>)
    target_link_libraries(botw_decomp PRIVATE botw_runtime)
else()
    add_library(botw_decomp STATIC $<TARGET_OBJECTS:botw_decomp_objs>)
    target_link_libraries(botw_decomp PUBLIC botw_runtime)
endif()

include(CTest)
if(BOTW_BUILD_ORACLE AND NOT BOTW_NATIVE_LAYOUT)
    add_subdirectory(tools/oracle)
endif()
