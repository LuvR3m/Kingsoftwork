#include <iostream>
#include <string>

#include "alloc_counter.hpp"
#include "json.h"

#ifdef _WIN32
#include <windows.h>
#endif

// ============================================================================
// 任务 2：用内存分配计数器观察 simpleson 的内存行为
//   观察点：解析、析构、按键取值、序列化各阶段到底申请了多少次 / 多少字节内存。
// ============================================================================

// 生成一个包含 fieldCount 个字段的 JSON 对象
std::string makeJsonObject(int fieldCount) {
    std::string json = "{";
    for (int i = 0; i < fieldCount; ++i) {
        if (i > 0) {
            json += ",";
        }
        // key 和 value 都超过 15 字符，绕过 MSVC 的 SSO（短字符串优化），
        // 保证每次字符串创建都会真实申请堆内存
        json += "\"long_field_name_" + std::to_string(i) + "\":\"long_value_data_" + std::to_string(i) + "\"";
    }
    json += "}";
    return json;
}

// 生成一个包含 elementCount 个元素的 JSON 数组
std::string makeJsonArray(int elementCount) {
    std::string json = "[";
    for (int i = 0; i < elementCount; ++i) {
        if (i > 0) {
            json += ",";
        }
        json += "\"long_item_value_" + std::to_string(i) + "\"";
    }
    json += "]";
    return json;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif

    std::cout << "************************************************************" << std::endl;
    std::cout << "*  simpleson 内存分配分析                                  *" << std::endl;
    std::cout << "************************************************************" << std::endl;

    // ---------------- 实验 1：小 JSON ----------------
    {
        std::string input = R"({"name_of_student":"Tom_the_great_one","age_of_student":25})";
        std::cout << std::endl << "--- 实验 1：小 JSON ---" << std::endl;

        AllocCounter::reset();
        {
            json::jobject obj = json::jobject::parse(input.c_str());
        } // obj 在这里析构
        AllocCounter::report("解析 + 析构");
    }

    // ---------------- 实验 2：中等 JSON（10 个字段） ----------------
    {
        std::string input = makeJsonObject(10);
        std::cout << std::endl << "--- 实验 2：中等 JSON（10 字段）---" << std::endl;

        AllocCounter::reset();
        {
            json::jobject obj = json::jobject::parse(input.c_str());
        }
        AllocCounter::report("解析 + 析构");
    }

    // ---------------- 实验 3：大 JSON（100 个字段） ----------------
    {
        std::string input = makeJsonObject(100);
        std::cout << std::endl << "--- 实验 3：大 JSON（100 字段）---" << std::endl;

        AllocCounter::reset();
        {
            json::jobject obj = json::jobject::parse(input.c_str());
        }
        AllocCounter::report("解析 + 析构");
    }

    // ---------------- 实验 4：JSON 数组（100 个元素） ----------------
    {
        std::string input = makeJsonArray(100);
        std::cout << std::endl << "--- 实验 4：JSON 数组（100 元素）---" << std::endl;

        AllocCounter::reset();
        {
            json::jobject obj = json::jobject::parse(input.c_str());
        }
        AllocCounter::report("解析 + 析构");
    }

    // ---------------- 实验 5：访问值的内存开销 ----------------
    {
        std::string input = R"({"name_of_student":"Tom_the_great_one","age_of_student":25,"city_of_student":"Beijing"})";
        json::jobject obj = json::jobject::parse(input.c_str());
        std::cout << std::endl << "--- 实验 5：访问一个 string 值的内存开销 ---" << std::endl;

        AllocCounter::reset();
        {
            std::string name = obj["name_of_student"]; // 这次访问要拷贝多少内存？
        }
        AllocCounter::report("读取 obj[\"name_of_student\"]");

        AllocCounter::reset();
        {
            int age = obj["age_of_student"]; // 读取 int 值呢？
        }
        AllocCounter::report("读取 obj[\"age_of_student\"]");
    }

    // ---------------- 实验 6：序列化的内存开销 ----------------
    {
        std::string input = makeJsonObject(50);
        json::jobject obj = json::jobject::parse(input.c_str());

        std::cout << std::endl << "--- 实验 6：序列化 50 字段对象 ---" << std::endl;

        AllocCounter::reset();
        {
            std::string output = obj.as_string();
        }
        AllocCounter::report("as_string()");

        AllocCounter::reset();
        {
            std::string output = obj.pretty();
        }
        AllocCounter::report("pretty()");
    }

    return 0;
}
