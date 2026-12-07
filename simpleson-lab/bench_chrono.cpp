/*!
 * \file bench_chrono.cpp
 * \brief 轻量基准测试（std::chrono），用于优化前后 A/B 对比
 *
 * 同一份源码分别链接「原始 simpleson（json.h.bak / json.cpp.bak）」与「优化后 simpleson」，
 * 在两个构建目录里各跑一次，比较 ns/op 即可量化优化收益。
 * 输出为可直接粘贴到报告的表格行：RESULT <用例> <迭代次数> <总耗时 ns> <单次 ns>
 */

#include "json.h"

#include <chrono>
#include <cstdio>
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

volatile size_t g_sink = 0; // 防止编译器把被测代码优化掉

template <typename Fn>
void bench(const char *name, int iters, Fn fn)
{
    // 预热，避免首次分配器/缓存冷启动影响
    for (int i = 0; i < iters / 10 + 1; ++i) fn();

    const auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < iters; ++i) fn();
    const auto t1 = std::chrono::steady_clock::now();

    const double total_ns = std::chrono::duration<double, std::nano>(t1 - t0).count();
    std::printf("RESULT %-22s %8d %14.0f %10.2f\n", name, iters, total_ns, total_ns / iters);
}

} // namespace

int main()
{
    SetConsoleOutputCP(65001);

    const std::string small_json = "{\"name_of_student\":\"Tom_the_great_one\",\"age_of_student\":25}";
    const std::string obj10 = makeJsonObject(10);
    const std::string obj100 = makeJsonObject(100);
    const std::string arr100 = makeJsonArray(100);

    std::printf("%-24s %8s %14s %10s\n", "case", "iters", "total_ns", "ns/op");

    bench("parse_small", 20000, [&] {
        json::jobject obj = json::jobject::parse(small_json.c_str());
        g_sink += obj.size();
    });

    bench("parse_object10", 10000, [&] {
        json::jobject obj = json::jobject::parse(obj10.c_str());
        g_sink += obj.size();
    });

    bench("parse_object100", 2000, [&] {
        json::jobject obj = json::jobject::parse(obj100.c_str());
        g_sink += obj.size();
    });

    bench("parse_array100", 2000, [&] {
        json::jobject obj = json::jobject::parse(arr100.c_str());
        g_sink += obj.size();
    });

    json::jobject obj50 = json::jobject::parse(makeJsonObject(50).c_str());

    bench("as_string_50", 20000, [&] {
        std::string out = obj50.as_string();
        g_sink += out.size();
    });

    bench("pretty_50", 5000, [&] {
        std::string out = obj50.pretty();
        g_sink += out.size();
    });

    json::jobject obj_small = json::jobject::parse(small_json.c_str());
    bench("access_string", 100000, [&] {
        std::string v = obj_small["name_of_student"];
        g_sink += v.size();
    });

    bench("access_int", 100000, [&] {
        int v = obj_small["age_of_student"];
        g_sink += (size_t)v;
    });

    std::printf("sink=%zu\n", g_sink);
    return 0;
}
