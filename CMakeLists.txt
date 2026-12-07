cmake_minimum_required(VERSION 3.10)
project(MySweetHome CXX)

# C++98 zorunlu
set(CMAKE_CXX_STANDARD 98)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Uyarılar
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Modüller (bağımlılık sırasıyla: en alttan en üste)
add_subdirectory(common)
add_subdirectory(devices)
add_subdirectory(core)
add_subdirectory(ui)

# Ana program
add_executable(msh main.cpp)
target_link_libraries(msh PRIVATE msh_ui)
