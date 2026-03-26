cmake_minimum_required(VERSION 3.16)

project(edge_control_hub VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(edge_control_hub
    src/main.cpp
    src/devices/device.cpp
    src/devices/device_manager.cpp
)

target_include_directories(edge_control_hub
    PRIVATE
        include
)
