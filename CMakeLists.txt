cmake_minimum_required(VERSION 3.20)

project(BaseAppProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Проверяем, что используется компилятор MSVC (Visual Studio)
if(MSVC)
    # Включаем флаг компиляции ASan
    add_compile_options(/fsanitize=address)
    
    # Отключаем оптимизации и включаем отладочную информацию для точных логов
    add_compile_options(/Od /Zi)
    
    # Передаем флаг ASan линкеру, чтобы подключить нужные библиотеки (.lib)
    add_link_options(/fsanitize=address)
endif()

add_subdirectory(libs/WinDizel) 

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