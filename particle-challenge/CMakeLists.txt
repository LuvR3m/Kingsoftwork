cmake_minimum_required(VERSION 3.16)
project(particle_challenge CXX)

# ------------------------------ 基础设置 ------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    # /utf-8 必须加：源码含中文注释，否则中文代码页下会吞掉后续代码
    add_compile_options(/utf-8 /W4 /O2 /D_CRT_SECURE_NO_WARNINGS)
endif()

# ------------------------------ 目标 ------------------------------
add_executable(particle_bench main.cpp)
