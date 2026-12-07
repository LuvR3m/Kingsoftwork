/*!
 * \file main.cpp
 * \brief 23 种设计模式代码示例（课设要求 22 种，按课件顺序）—— 依次调用各模式示例
 */

#include "demos.h"

#include <iostream>

#if defined(_WIN32)
#include <windows.h>
#endif

namespace
{

void printBanner()
{
    std::cout << "==============================================================\n";
    std::cout << " 设计模式代码示例（22 个模式，按课件顺序）\n";
    std::cout << " 每个模式一个独立示例，main() 中依次调用\n";
    std::cout << "==============================================================\n";
}

void printSummary()
{
    std::cout << "\n==============================================================\n";
    std::cout << " 全部 22 个设计模式示例运行完毕\n";
    std::cout << "==============================================================\n";
}

} // namespace

int main()
{
#if defined(_WIN32)
    // 控制台切到 UTF-8，保证中文输出不乱码
    SetConsoleOutputCP(CP_UTF8);
#endif

    printBanner();

    demo01_singleton();
    demo02_factory();
    demo03_observer();
    demo04_strategy();
    demo05_state();
    demo06_visitor();
    demo07_interpreter();
    demo08_flyweight();
    demo09_mediator();
    demo10_chain();
    demo11_bridge();
    demo12_proxy();
    demo13_adapter();
    demo14_decorator();
    demo15_facade();
    demo16_composite();
    demo17_builder();
    demo18_memento();
    demo19_prototype();
    demo20_iterator();
    demo21_template_method();
    demo22_command();

    printSummary();
    return 0;
}
