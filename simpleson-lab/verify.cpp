/*!
 * \file verify.cpp
 * \brief 行为一致性验证：优化前后两个构建的 stdout 逐字节对比，必须完全一致
 *
 * 用法：把优化版与原始版（json.h.bak / json.cpp.bak）各构建一次，分别运行本程序，
 * 用 fc / diff 比较两份输出即可确认优化没有改变语义。
 */

#include "json.h"

#include <iostream>
#include <string>
#include <vector>
#include <windows.h>

namespace
{

std::string makeJsonObject(int fieldCount)
{
    std::string json = "{";
    for (int i = 0; i < fieldCount; ++i)
    {
        if (i > 0) json += ",";
        json += "\"long_field_name_" + std::to_string(i) + "\":\"long_value_data_" + std::to_string(i) + "\"";
    }
    json += "}";
    return json;
}

std::string makeJsonArray(int elementCount)
{
    std::string json = "[";
    for (int i = 0; i < elementCount; ++i)
    {
        if (i > 0) json += ",";
        json += "\"long_item_value_" + std::to_string(i) + "\"";
    }
    json += "]";
    return json;
}

void dump(const std::string &title, const json::jobject &obj)
{
    std::cout << "===== " << title << " =====\n";
    std::cout << "[as_string]\n" << obj.as_string() << "\n";
    std::cout << "[pretty]\n" << obj.pretty() << "\n";
    std::cout << "[size] " << obj.size() << " [is_array] " << obj.is_array() << "\n";

    // 序列化 → 反序列化 → 再序列化，两轮结果必须一致
    json::jobject again = json::jobject::parse(obj.as_string());
    std::cout << "[roundtrip] " << again.as_string() << "\n";
    std::cout << "[roundtrip_eq] " << (again == obj ? "true" : "false") << "\n";
    std::cout << "[keys]";
    std::vector<std::string> keys = obj.list_keys();
    for (size_t i = 0; i < keys.size() && i < 5; ++i) std::cout << " " << keys[i];
    std::cout << "\n\n";
}

} // namespace

int main()
{
    SetConsoleOutputCP(65001);

    // ---------- 1. 嵌套结构 ----------
    {
        const std::string input =
            "{"
            "\"name\":\"张三\","
            "\"age\":22,"
            "\"university\":\"清华大学\","
            "\"scores\":[95,88,92],"
            "\"graduated\":false,"
            "\"profile\":{\"city\":\"北京\",\"tags\":[\"a\",\"b\"],\"active\":true},"
            "\"empty_obj\":{},"
            "\"empty_arr\":[]"
            "}";
        json::jobject obj = json::jobject::parse(input.c_str());
        dump("nested", obj);
    }

    // ---------- 2. 取值与类型转换 ----------
    {
        const std::string input =
            "{"
            "\"name_of_student\":\"Tom_the_great_one\","
            "\"age_of_student\":25,"
            "\"score\":91.5,"
            "\"passed\":true,"
            "\"nums\":[1,2,3],"
            "\"pi\":[3.25,2.5]"
            "}";
        json::jobject obj = json::jobject::parse(input.c_str());
        std::string name = obj["name_of_student"];
        int age = obj["age_of_student"];
        double score = obj["score"];
        std::string passed_text = obj["passed"];   // 布尔值序列化为 "true"/"false"
        bool passed = (passed_text == "true");
        std::vector<int> nums = obj["nums"];
        std::vector<double> pi = obj["pi"];

        std::cout << "===== access =====\n";
        std::cout << "name=" << name << "\n";
        std::cout << "age=" << age << "\n";
        std::cout << "score=" << score << "\n";
        std::cout << "passed=" << (passed ? "true" : "false") << "\n";
        std::cout << "nums=";
        for (size_t i = 0; i < nums.size(); ++i) std::cout << (i ? "," : "") << nums[i];
        std::cout << "\npi=";
        for (size_t i = 0; i < pi.size(); ++i) std::cout << (i ? "," : "") << pi[i];
        std::cout << "\n";
        std::cout << "has_key(name_of_student)=" << (obj.has_key(std::string("name_of_student")) ? "true" : "false") << "\n";
        std::cout << "has_key(not_exist)=" << (obj.has_key(std::string("not_exist")) ? "true" : "false") << "\n\n";
    }

    // ---------- 3. 写入、修改、删除 ----------
    {
        json::jobject obj = json::jobject::parse("{\"a\":1,\"b\":2}");
        obj["a"] = 10;
        obj["c"] = "hello";
        obj["flag"].set_boolean(false);
        obj["arr"] = std::vector<int>{7, 8, 9};
        obj["strs"] = std::vector<std::string>{"x", "y"};
        obj.remove(std::string("b"));
        dump("mutate", obj);

        std::cout << "===== mutate_details =====\n";
        std::cout << "a=" << (int)obj["a"] << "\n";
        std::string flag_text = obj["flag"];
        std::cout << "flag=" << flag_text << "\n";
        std::cout << "arr0=" << (int)obj["arr"].array(0) << "\n";
        std::cout << "strs0=" << (std::string)obj["strs"].array(0) << "\n\n";
    }

    // ---------- 4. 生成的大对象 / 大数组 ----------
    {
        json::jobject obj = json::jobject::parse(makeJsonObject(10));
        std::cout << "===== generated_object10 =====\n";
        std::cout << obj.as_string() << "\n";
        std::cout << "pretty_prefix\n" << obj.pretty().substr(0, 200) << "\n\n";

        json::jobject arr = json::jobject::parse(makeJsonArray(10));
        std::cout << "===== generated_array10 =====\n";
        std::cout << arr.as_string() << "\n";
        std::cout << "pretty_prefix\n" << arr.pretty().substr(0, 200) << "\n\n";
    }

    // ---------- 5. 边界情况 ----------
    {
        json::jobject empty_obj = json::jobject::parse("{}");
        json::jobject empty_arr = json::jobject::parse("[]");
        std::cout << "===== edge =====\n";
        std::cout << "empty_obj.as_string=" << empty_obj.as_string() << "\n";
        std::cout << "empty_obj.pretty=" << empty_obj.pretty() << "\n";
        std::cout << "empty_arr.as_string=" << empty_arr.as_string() << "\n";
        std::cout << "empty_arr.pretty=" << empty_arr.pretty() << "\n";
        std::cout << "empty_obj==empty_arr: " << (empty_obj == empty_arr ? "true" : "false") << "\n";

        json::jobject bad;
        std::cout << "tryparse(bad)=" << (json::jobject::tryparse("not json", bad) ? "true" : "false") << "\n\n";
    }

    std::cout << "ALL DONE\n";
    return 0;
}
