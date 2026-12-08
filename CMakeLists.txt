cmake_minimum_required(VERSION 3.10)
project(MySweetHome CXX)

include(cmake/MshSettings.cmake)

# Modüller (bağımlılık sırasıyla: en alttan en üste)
add_subdirectory(common)
add_subdirectory(devices)
add_subdirectory(core)
add_subdirectory(ui)

# Ana program
add_executable(msh main.cpp)
target_link_libraries(msh PRIVATE msh_ui)
