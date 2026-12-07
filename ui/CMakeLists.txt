add_library(msh_ui
    Menu.cpp
)
target_include_directories(msh_ui PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(msh_ui PUBLIC msh_core)

