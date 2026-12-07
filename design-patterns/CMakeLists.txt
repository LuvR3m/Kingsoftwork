cmake_minimum_required(VERSION 3.16)
project(design_patterns CXX)

# ------------------------------ 基础设置 ------------------------------
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if (MSVC)
    # 源码含中文注释与中文字符串，MSVC 必须显式 /utf-8
    add_compile_options(/utf-8 /W4 /O2 /D_CRT_SECURE_NO_WARNINGS)
endif()

# ------------------------------ 源文件（每个模式一个 .cpp） ------------------------------
set(PATTERN_SOURCES
    patterns/01_singleton.cpp
    patterns/02_factory.cpp
    patterns/03_observer.cpp
    patterns/04_strategy.cpp
    patterns/05_state.cpp
    patterns/06_visitor.cpp
    patterns/07_interpreter.cpp
    patterns/08_flyweight.cpp
    patterns/09_mediator.cpp
    patterns/10_chain.cpp
    patterns/11_bridge.cpp
    patterns/12_proxy.cpp
    patterns/13_adapter.cpp
    patterns/14_decorator.cpp
    patterns/15_facade.cpp
    patterns/16_composite.cpp
    patterns/17_builder.cpp
    patterns/18_memento.cpp
    patterns/19_prototype.cpp
    patterns/20_iterator.cpp
    patterns/21_template_method.cpp
    patterns/22_command.cpp
)

add_executable(design_patterns main.cpp ${PATTERN_SOURCES})
# patterns/ 下的文件通过 "demos.h" 引用根目录的头文件
target_include_directories(design_patterns PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
