cmake_minimum_required(VERSION 4.1)
project(AOC_2026)

file(GLOB_RECURSE COMMON_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/*.cpp"
)

add_library(COMMON_LIB ${COMMON_SOURCES})
target_include_directories(COMMON_LIB PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/include"
)

# Day Executables
add_executable(day_01 
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d01.cpp"
)
target_link_libraries(day_01 PRIVATE COMMON_LIB)