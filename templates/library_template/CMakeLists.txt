# Это шаблон CMakeLists.txt для каждой библиотеки
# LIBRARY_NAME будет заменено на уникальное имя библиотеки

cmake_minimum_required(VERSION 3.15)
project(LIBRARY_NAME VERSION 1.0.0 LANGUAGES CXX)

# Создаем библиотеку
add_library(${PROJECT_NAME} 
    src/calculator.cpp
)

# Настраиваем включение заголовочных файлов
target_include_directories(${PROJECT_NAME}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Устанавливаем параметры компиляции
target_compile_features(${PROJECT_NAME} PUBLIC cxx_std_17)
