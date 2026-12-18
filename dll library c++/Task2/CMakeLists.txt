
cmake_minimum_required(VERSION 3.20)
project(Task2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(MathLibTask2 SHARED MathLib.cpp)
set_target_properties(MathLibTask2 PROPERTIES OUTPUT_NAME MathLib)
target_compile_definitions(MathLibTask2 PRIVATE MATHLIB_EXPORTS)

add_executable(Task2 main.cpp)
target_link_libraries(Task2 PRIVATE MathLibTask2)
