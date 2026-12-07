add_library(msh_devices
    Device.cpp
)
target_include_directories(msh_devices PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(msh_devices PUBLIC msh_common)
