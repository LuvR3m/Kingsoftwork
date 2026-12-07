#include <iostream>
#include <string>

#include "alloc_counter.hpp"
#include "json.h"

#ifdef _WIN32
#include <windows.h>
#endif

// ============================================================================
// 优化示例：把 parse 的入参从“按值传递”改成“const 引用传递”
//
// 优化前：static inline jobject parse(const std::string input)   // 拷贝一次 std::string
// 优化后：static inline jobject parse(const std::string &input)  // 只传引用，零拷贝
//
// 本程序在优化前后各运行一次，用 AllocCounter 对比解析一个小 JSON 的分配次数。
// ============================================================================

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    std::string input = R"({"name_of_student":"Tom_the_great_one","age_of_student":25})";

    std::cout << "输入 JSON：" << input << std::endl << std::endl;

    AllocCounter::reset();
    {
        json::jobject obj = json::jobject::parse(input); // 默认会较少引用（按值拷贝一份 input）
    } // obj 在这里析构，所有内存被释放
    AllocCounter::report("解析 + 析构");

    return 0;
}
