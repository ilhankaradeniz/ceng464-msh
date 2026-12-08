cmake_minimum_required(VERSION 3.10)
project(msh_common CXX)
include(${CMAKE_CURRENT_LIST_DIR}/../cmake/MshSettings.cmake)

add_library(msh_common
    Logger.cpp
)
target_include_directories(msh_common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(common_test test_main.cpp)
target_link_libraries(common_test PRIVATE msh_common)
