# ============================================================================
# simpleson 性能分析与优化实验（第 28 届 C++ 菁英工程师计划 · C++ 工程化）
#
# 目录说明：
#   simpleson/                  simpleson 库源码（json.h / json.cpp），另存 .bak 原始备份
#   main.cpp                    任务 1：解析 → 读取 → 序列化 的完整示例
#   simpleson_memory_test.cpp   任务 2：内存分配统计实验
#   test.cpp                    优化示例：const 引用传参前后的对照测试
#   verify.cpp                  行为一致性验证（优化前后 stdout 逐字节对比）
#   bench_chrono.cpp            轻量基准测试（std::chrono），优化前后 A/B
#   bench/bench.cpp             Google Benchmark 基准测试（可选依赖）
#
# A/B 对比用法：
#   cmake -S . -B build-opt                                  # 优化版
#   cmake -S . -B build-orig -DSIMPLESON_DIR=<原始源码目录>   # 原始版（.bak 改名后的副本）
# ============================================================================
cmake_minimum_required(VERSION 3.16)
project(simpleson_lab CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

if(MSVC)
    # /utf-8：源码与执行字符集都按 UTF-8 处理，避免中文注释在 GBK 代码页下被误解析
    # _CRT_SECURE_NO_WARNINGS：库内部使用 sscanf 做数值转换，屏蔽 MSVC 的安全告警
    add_compile_options(/utf-8 /W3 /D_CRT_SECURE_NO_WARNINGS)
endif()

# 库源码目录可切换：默认用优化后的 simpleson/，做 A/B 时指向 .bak 还原出的目录
set(SIMPLESON_DIR "${CMAKE_CURRENT_SOURCE_DIR}/simpleson"
    CACHE PATH "Directory containing simpleson json.h / json.cpp")

# ---------------------------------------------------------------- 核心库
add_library(simpleson STATIC "${SIMPLESON_DIR}/json.cpp")
target_include_directories(simpleson PUBLIC "${SIMPLESON_DIR}")
if(MSVC)
    target_compile_options(simpleson PRIVATE /W4)
else()
    target_compile_options(simpleson PRIVATE -Wall -Wextra)
endif()

# ---------------------------------------------------------------- 任务 1
add_executable(main main.cpp)
target_link_libraries(main PRIVATE simpleson)

# ---------------------------------------------------------------- 任务 2
add_executable(memory_test simpleson_memory_test.cpp)
target_link_libraries(memory_test PRIVATE simpleson)

# ---------------------------------------------------------------- 优化对照
add_executable(example_test test.cpp)
target_link_libraries(example_test PRIVATE simpleson)

# ---------------------------------------------------------------- 一致性与基准
add_executable(verify verify.cpp)
target_link_libraries(verify PRIVATE simpleson)

add_executable(bench_chrono bench_chrono.cpp)
target_link_libraries(bench_chrono PRIVATE simpleson)

# ---------------------------------------------------------------- Google Benchmark（可选）
# 依赖 Google Benchmark；默认关闭，开启方式：
#   cmake -DSIMPLESON_BENCH=ON -DBENCHMARK_DIR=<benchmark 源码目录> ..
option(SIMPLESON_BENCH "Build Google Benchmark suite" OFF)
if(SIMPLESON_BENCH)
    add_subdirectory(${BENCHMARK_DIR} ${CMAKE_BINARY_DIR}/benchmark)
    add_executable(bench bench/bench.cpp)
    target_link_libraries(bench PRIVATE simpleson benchmark::benchmark)
endif()
