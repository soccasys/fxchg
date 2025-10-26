cmake_minimum_required(VERSION 3.10)

project(fxchg C)

# Set the C standard to C11
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED True)

add_executable(fxchg src/fxchg.c)

target_compile_options(fxchg PRIVATE -Wall -Wextra)
