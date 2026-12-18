cmake_minimum_required(VERSION 3.20)
project(Task3 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ArrayLib SHARED ArrayLib.cpp)
target_compile_definitions(ArrayLib PRIVATE ARRAYLIB_EXPORTS)
add_executable(Task3 main.cpp)
target_link_libraries(Task3 PRIVATE ArrayLib)
