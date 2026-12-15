cmake_minimum_required(VERSION 3.10)
project(msh_devices CXX)
include(${CMAKE_CURRENT_LIST_DIR}/../cmake/MshSettings.cmake)

# Tek başına derlenirken alt modülü de ekle
if(NOT TARGET msh_common)
    add_subdirectory(${CMAKE_CURRENT_LIST_DIR}/../common ${CMAKE_BINARY_DIR}/common)
endif()

add_library(msh_devices
    Device.cpp
    DeviceFactory.cpp
    Alarm.cpp
    Light.cpp
    Camera.cpp
    TV.cpp
    SoundSystem.cpp
    Detector.cpp
    ChinaLight.cpp
    ChinaLightAdapter.cpp
    ConfigInput.cpp
    Sensor.cpp
)

target_include_directories(msh_devices PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(msh_devices PUBLIC msh_common)

add_executable(devices_test test_main.cpp)
target_link_libraries(devices_test PRIVATE msh_devices)