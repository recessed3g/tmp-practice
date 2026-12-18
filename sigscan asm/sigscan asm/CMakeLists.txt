cmake_minimum_required(VERSION 3.20)
project(sigscan C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_ASM_NASM_OBJECT_FORMAT elf64)
enable_language(ASM_NASM)
set(CMAKE_ASM_NASM_FLAGS_DEBUG "-g -F dwarf")

set(SIG_VARIANT "1" CACHE STRING "Signature variant (1-8)")
if(NOT SIG_VARIANT MATCHES "^[1-8]$")
    message(FATAL_ERROR "SIG_VARIANT must be from 1 to 8")
endif()

add_executable(sigscan src/main.c src/scanner.asm)
target_compile_definitions(sigscan PRIVATE SIG_VARIANT=${SIG_VARIANT})
