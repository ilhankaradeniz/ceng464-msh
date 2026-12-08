cmake_minimum_required(VERSION 3.10)
project(msh_core CXX)
include(${CMAKE_CURRENT_LIST_DIR}/../cmake/MshSettings.cmake)

# Tek başına derlenirken alt modülü de ekle
if(NOT TARGET msh_devices)
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../devices ${CMAKE_BINARY_DIR}/devices)
endif()

add_library(msh_core
    DeviceManager.cpp
    SmartHome.cpp
    State.cpp
    StateHistory.cpp
    Mode.cpp
    DeviceLabel.cpp
    FailureNotifier.cpp
)
target_include_directories(msh_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(msh_core PUBLIC msh_devices)

add_executable(core_test 
test_main.cpp 
tests/DeviceManagerTests.cpp 
tests/StateHistoryTests.cpp
tests/ModeTests.cpp
tests/FailureNotifierTests.cpp
tests/SmartHomeTests.cpp
)
target_link_libraries(core_test PRIVATE msh_core)
