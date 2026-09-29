cmake_minimum_required(VERSION 3.20)

project(BaseAppProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_subdirectory(WinDizel) 

add_library(BaseApp STATIC
    src/Core/Application.cpp
)

target_include_directories(BaseApp
    PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/src"
)

target_link_libraries(BaseApp PUBLIC WinDizel)

add_executable(BaseAppApp Sandbox/main.cpp)

target_link_libraries(BaseAppApp PRIVATE BaseApp)