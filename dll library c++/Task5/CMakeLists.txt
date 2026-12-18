cmake_minimum_required(VERSION 3.20)
project(Task5 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(Statistics SHARED Statistics.cpp)
set_target_properties(Statistics PROPERTIES PREFIX "")
target_compile_definitions(Statistics PRIVATE STATISTICS_EXPORTS)

add_executable(Task5 main.cpp)

add_custom_command(TARGET Task5 POST_BUILD
COMMAND ${CMAKE_COMMAND} -E copy_if_different
$<TARGET_FILE:Statistics>
$<TARGET_FILE_DIR:Task5>
)
