cmake_minimum_required(VERSION 3.10)

# Project Name
project(CustomHeapAllocator VERSION 1.0)

# C++ Standard (C++17 for thread safety features)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Include directories (Where .h files are located)
include_directories(include)

# Create Executable
# IMPORTANT: You must include both main.cpp AND HeapAllocator.cpp
add_executable(heap_demo src/main.cpp src/HeapAllocator.cpp)

# Compiler Flags (Enable warnings for quality code)
if(MSVC)
    target_compile_options(heap_demo PRIVATE /W4)
else()
    target_compile_options(heap_demo PRIVATE -Wall -Wextra -pedantic)
endif()