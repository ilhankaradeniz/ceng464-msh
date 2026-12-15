cmake_minimum_required(VERSION 3.10)
project(msh_ui CXX)
include(${CMAKE_CURRENT_LIST_DIR}/../cmake/MshSettings.cmake)

# Tek başına derlenirken alt modülü de ekle
if(NOT TARGET msh_core)
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../core ${CMAKE_BINARY_DIR}/core)
endif()

add_library(msh_ui
    Menu.cpp
    ConsoleTimer.cpp
    EmergencyFlow.cpp
    SecurityFlow.cpp
    DetectionFlow.cpp
    EmergencyDispatcher.cpp
    Prompt.cpp
    MenuCommand.cpp
    InfoCommands.cpp
    SystemCommands.cpp
    DeviceCommands.cpp
    SimulateEventCommand.cpp
    MenuInvoker.cpp
)
target_include_directories(msh_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(msh_ui PUBLIC msh_core)

add_executable(ui_test test_main.cpp)
target_link_libraries(ui_test PRIVATE msh_ui)
