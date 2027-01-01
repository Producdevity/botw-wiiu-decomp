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
file(GLOB_RECURSE BOTW_LIB_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/lib/*.cpp"
)
file(GLOB_RECURSE BOTW_GAME_SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/src/KingSystem/*.cpp"
    "${PROJECT_SOURCE_DIR}/src/Game/*.cpp"
)

set(BOTW_DECOMP_INCLUDES
    ${PROJECT_SOURCE_DIR}/include
    ${PROJECT_SOURCE_DIR}/lib/sead/include
    ${PROJECT_SOURCE_DIR}/lib/agl/include
    ${PROJECT_SOURCE_DIR}/lib/gsys/include
    ${PROJECT_SOURCE_DIR}/lib/EventFlow/include
    ${PROJECT_SOURCE_DIR}/lib/xlink2/include
    ${PROJECT_SOURCE_DIR}/lib/hkStubs/include
    ${PROJECT_SOURCE_DIR}/src
)
set(BOTW_DECOMP_WARN_FLAGS
    -Wall -Wextra -Wold-style-cast -Wno-unused-parameter -Wno-invalid-offsetof -fno-strict-aliasing
)

add_library(botw_lib_objs OBJECT ${BOTW_LIB_SOURCES})
set_target_properties(botw_lib_objs PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(botw_lib_objs PUBLIC ${BOTW_DECOMP_INCLUDES})
target_link_libraries(botw_lib_objs PUBLIC botw_runtime)
target_compile_options(botw_lib_objs PRIVATE ${BOTW_DECOMP_WARN_FLAGS})
target_precompile_headers(botw_lib_objs PRIVATE "${PROJECT_SOURCE_DIR}/include/botw/abi.h")

add_library(botw_game_objs OBJECT ${BOTW_GAME_SOURCES})
set_target_properties(botw_game_objs PROPERTIES POSITION_INDEPENDENT_CODE ON)
target_include_directories(botw_game_objs PUBLIC ${BOTW_DECOMP_INCLUDES})
target_link_libraries(botw_game_objs PUBLIC botw_runtime)
target_compile_options(botw_game_objs PRIVATE ${BOTW_DECOMP_WARN_FLAGS})
target_precompile_headers(botw_game_objs PRIVATE "${PROJECT_SOURCE_DIR}/src/KingSystem/ActorSystem/actAiActionBase.h")

if(NOT BOTW_NATIVE_LAYOUT)
    add_library(botw_decomp SHARED $<TARGET_OBJECTS:botw_lib_objs> $<TARGET_OBJECTS:botw_game_objs>)
    target_link_libraries(botw_decomp PRIVATE botw_runtime)
    add_library(botw_mutation_deps STATIC EXCLUDE_FROM_ALL
        $<TARGET_OBJECTS:botw_lib_objs> $<TARGET_OBJECTS:botw_game_objs>)

else()
    add_library(botw_decomp STATIC $<TARGET_OBJECTS:botw_lib_objs> $<TARGET_OBJECTS:botw_game_objs>)
    target_link_libraries(botw_decomp PUBLIC botw_runtime)
endif()

include(CTest)
if(BOTW_BUILD_ORACLE AND NOT BOTW_NATIVE_LAYOUT)
    add_subdirectory(tools/oracle)
endif()
