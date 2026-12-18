cmake_minimum_required(VERSION 3.20)
project(asm_starter LANGUAGES CXX ASM_NASM)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(VARIANT 1 CACHE STRING "Номер варианта (1-10)")

add_executable(task1
    task1/main.cpp
)

add_executable(task2
    task2/main.cpp
    task2/task2.asm
)
target_include_directories(task2 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common)
target_compile_definitions(task2 PRIVATE VARIANT=${VARIANT})

add_executable(task3
    task3/main.cpp
    task3/task3.asm
    task3/task3_var.asm
)
target_include_directories(task3 PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/common)
target_compile_definitions(task3 PRIVATE VARIANT=${VARIANT})

set(CMAKE_ASM_NASM_SOURCE_FILE_EXTENSIONS asm)
