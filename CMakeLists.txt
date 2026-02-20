cmake_minimum_required(VERSION 3.16)
project(crashme C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(crashme src/crashme.c)

# Helpful for debugging:
target_compile_options(crashme PRIVATE -g -O0 -Wall -Wextra -Wpedantic)
