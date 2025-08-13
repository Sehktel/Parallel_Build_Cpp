cmake_minimum_required(VERSION 3.15)
project(ParallelBuildTest VERSION 1.0.0 LANGUAGES CXX)

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Включаем поддержку ccache если он установлен
find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER "${CCACHE_PROGRAM}")
    message(STATUS "Using ccache: ${CCACHE_PROGRAM}")
endif()

# Включаем поддержку sccache если он установлен
find_program(SCCACHE_PROGRAM sccache)
if(SCCACHE_PROGRAM)
    set(CMAKE_CXX_COMPILER_LAUNCHER "${SCCACHE_PROGRAM}")
    message(STATUS "Using sccache: ${SCCACHE_PROGRAM}")
endif()

# Опции для параллельной сборки
set(CMAKE_PARALLEL_LEVEL 8 CACHE STRING "Parallel build level")
message(STATUS "Parallel build level: ${CMAKE_PARALLEL_LEVEL}")

# Добавляем подпроекты (будут добавлены автоматически скриптом)
add_subdirectory(libraries)
