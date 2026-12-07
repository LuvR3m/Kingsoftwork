/*!
 * \file bench/bench.cpp
 * \brief Google Benchmark 版基准测试（可选）
 *
 * 启用方式（需先准备 benchmark 源码目录）：
 *   git clone --depth 1 https://github.com/google/benchmark ..\third_party\benchmark
 *   cmake -S . -B build -DSIMPLESON_BENCH=ON -DBENCHMARK_DIR=..\third_party\benchmark
 *
 * 优化前后对比：把 simpleson 换成原始 .bak 版本再编一次，比较同一组用例的耗时。
 */

#include <benchmark/benchmark.h>

#include "json.h"

#include <string>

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

void BM_ParseObject100(benchmark::State &state)
{
    const std::string input = makeJsonObject(100);
    for (auto _ : state)
    {
        json::jobject obj = json::jobject::parse(input);
        benchmark::DoNotOptimize(obj.size());
    }
}
BENCHMARK(BM_ParseObject100);

void BM_ParseArray100(benchmark::State &state)
{
    const std::string input = makeJsonArray(100);
    for (auto _ : state)
    {
        json::jobject obj = json::jobject::parse(input);
        benchmark::DoNotOptimize(obj.size());
    }
}
BENCHMARK(BM_ParseArray100);

void BM_AsString50(benchmark::State &state)
{
    json::jobject obj = json::jobject::parse(makeJsonObject(50));
    for (auto _ : state)
    {
        std::string out = obj.as_string();
        benchmark::DoNotOptimize(out);
    }
}
BENCHMARK(BM_AsString50);

void BM_Pretty50(benchmark::State &state)
{
    json::jobject obj = json::jobject::parse(makeJsonObject(50));
    for (auto _ : state)
    {
        std::string out = obj.pretty();
        benchmark::DoNotOptimize(out);
    }
}
BENCHMARK(BM_Pretty50);

void BM_AccessString(benchmark::State &state)
{
    json::jobject obj = json::jobject::parse("{\"name_of_student\":\"Tom_the_great_one\",\"age_of_student\":25}");
    for (auto _ : state)
    {
        std::string name = obj["name_of_student"];
        benchmark::DoNotOptimize(name);
    }
}
BENCHMARK(BM_AccessString);

} // namespace

BENCHMARK_MAIN();
