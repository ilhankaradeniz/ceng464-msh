add_library(msh_core
    DeviceManager.cpp
    SmartHome.cpp
)
target_include_directories(msh_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(msh_core PUBLIC msh_devices)
