cmake_minimum_required(VERSION 3.20)
project(Task4 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Geometry SHARED Geometry.cpp)
set_target_properties(Geometry PROPERTIES PREFIX "")
target_compile_definitions(Geometry PRIVATE GEOMETRY_EXPORTS)

add_executable(Task4 main.cpp)

add_custom_command(TARGET Task4 POST_BUILD
COMMAND ${CMAKE_COMMAND} -E copy_if_different
$<TARGET_FILE:Geometry>
$<TARGET_FILE_DIR:Task4>
)
