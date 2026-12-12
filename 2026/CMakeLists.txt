cmake_minimum_required(VERSION 4.1)
project(AOC_2026)

file(GLOB_RECURSE COMMON_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/*.cpp"
)

add_library(COMMON_LIB ${COMMON_SOURCES})
target_include_directories(COMMON_LIB PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/include",
    "${CMAKE_CURRENT_SOURCE_DIR}/days/include"
)
###################
# Day Executables #
###################

add_executable(day_01
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d01.cpp"
)
target_link_libraries(day_01 PRIVATE COMMON_LIB)

add_executable(day_02
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d02.cpp"
)
target_link_libraries(day_02 PRIVATE COMMON_LIB)

add_executable(day_03
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d03.cpp"
)
target_link_libraries(day_03 PRIVATE COMMON_LIB)

add_executable(day_04
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d04.cpp"
)
target_link_libraries(day_04 PRIVATE COMMON_LIB)

add_executable(day_05
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d05.cpp"
)
target_link_libraries(day_05 PRIVATE COMMON_LIB)

add_executable(day_06
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d06.cpp"
)
target_link_libraries(day_06 PRIVATE COMMON_LIB)

add_executable(day_07
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d07.cpp"
)
target_link_libraries(day_07 PRIVATE COMMON_LIB)

add_executable(day_08
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d08.cpp"
)
target_link_libraries(day_08 PRIVATE COMMON_LIB)

add_executable(day_09
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d09.cpp"
)
target_link_libraries(day_09 PRIVATE COMMON_LIB)

add_executable(day_10
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d10.cpp"
)
target_link_libraries(day_10 PRIVATE COMMON_LIB)

add_executable(day_11
    "${CMAKE_CURRENT_SOURCE_DIR}/days/src/d11.cpp"
)
target_link_libraries(day_11 PRIVATE COMMON_LIB)