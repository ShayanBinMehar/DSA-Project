cmake_minimum_required(VERSION 3.14)
project(SortingAlgorithmVisualizerBenchmarkSuite LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

include_directories(include)

add_executable(dsa_lab
    src/main.cpp
    src/SortingAlgorithms.cpp
    src/Benchmark.cpp
    src/Visualizer.cpp
    src/DynamicArray.cpp
    src/DoublyLinkedList.cpp
    src/DatasetGenerator.cpp
)

