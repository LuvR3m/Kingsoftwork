# simpleson 改造：内存与性能度量驱动优化

> 课程：第 28 届 C++ 菁英工程师计划 · C++ 工程化
> 库：<https://github.com/gregjesl/simpleson>（单文件头 + 单文件实现的 JSON 库）

本目录完成两项任务，并在此基础上做了一次「先度量、再优化、再度量」的改造：

- **任务 1**：读源码，写第一个 JSON 解析程序，跑通 `解析 → 读取 → 序列化` 全流程（`main.cpp`）。
- **任务 2**：用自建的内存分配计数器，测出 simpleson 在典型场景下的分配行为，判断其内存设计是否合理（`simpleson_memory_test.cpp` + `alloc_counter.hpp`）。
- **改造**：在 `simpleson/json.h`、`simpleson/json.cpp` 上做针对性优化，并用同一套计数器与基准测试量化收益（原始文件备份为 `json.h.bak` / `json.cpp.bak`）。

## 1. 目录结构

```
simpleson-lab/
├── simpleson/
│   ├── json.h / json.cpp        优化后的库源码
│   └── json.h.bak / json.cpp.bak 优化前的原始文件（A/B 对比用）
├── alloc_counter.hpp            全局 operator new/delete 计数（16 字节头部记录大小、保证对齐）
├── main.cpp                     任务 1：解析 → 读取 → 序列化
├── simpleson_memory_test.cpp    任务 2：6 组内存分配实验
├── test.cpp                     示例优化（const 引用传参）的对照测试
├── verify.cpp                   行为一致性验证（优化前后 stdout 必须逐字节一致）
├── bench_chrono.cpp             轻量基准测试（std::chrono），优化前后 A/B
├── bench/bench.cpp              Google Benchmark 版本（可选，需 -DSIMPLESON_BENCH=ON）
└── CMakeLists.txt
```

## 2. 构建与运行

环境：Windows + VS 2022（MSVC 14.44）+ CMake 3.31。

```bat
:: 在 "x64 Native Tools Command Prompt for VS 2022" 中
cmake -S . -B build -G "NMake Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build            :: 或 cd build && nmake
build\main.exe                 :: 任务 1
build\memory_test.exe          :: 任务 2
build\verify.exe               :: 行为一致性
build\bench_chrono.exe         :: 基准测试
```

> MSVC 必须带 `/utf-8`（本工程已在 `CMakeLists.txt` 里统一加上）。否则中文注释在 GBK
> 代码页下会被解析错位，出现「C1004 意外的文件结尾」这类莫名其妙的报错。

A/B 对比（原始版 vs 优化版）：

```bat
cmake -S . -B build-opt
cmake -S . -B build-orig -DSIMPLESON_DIR=<把 .bak 还原成 json.h/json.cpp 的目录>
:: 两个目录各构建一次，分别运行 verify.exe 对比输出、bench_chrono.exe 对比耗时
```

## 3. 任务 1：解析 → 读取 → 序列化

`main.cpp` 解析一段含中文字符串、数字、数组、布尔值的 JSON，读取 `name`/`age`，修改
`age` 与 `graduated`，打印 `pretty()` 结果，再新建一个 `jobject` 输出 `as_string()`。运行结果：

```
姓名: 张三
年龄: 22

修改后的 JSON:
{
	"name": "张三",
	"age": 23,
	"university": "清华大学",
	"scores": [
		95,
		88,
		92
	],
	"graduated": true
}

新建的 JSON: {"project":"performance lab","version":1,"ready":true}
```

要点：`obj["age"] = 23`、`obj["graduated"].set_boolean(true)` 都通过 `proxy` 直接改写内部
序列化值；`pretty()` 会把嵌套的数组/对象重新 `parse` 一遍再缩进输出——这正是后面优化的重点之一。

## 4. 任务 2：内存分配基线（优化前）

`AllocCounter` 替换全局 `operator new/new[]/delete/delete[]`，在每块内存前留 16 字节记录
本身大小（并保持 16 字节对齐），从而统计「次数 / 字节 / 峰值 / 残留」。优化前的数据：

| 实验 | 场景 | 分配次数 | 分配字节 | 峰值 |
|---|---|---:|---:|---:|
| 1 | 小 JSON（2 字段） | 10 | 448 B | 224 B |
| 2 | 中等 JSON（10 字段） | 87 | 4 992 B | 2 144 B |
| 3 | 大 JSON（100 字段） | 813 | 52 878 B | 21 294 B |
| 4 | JSON 数组（100 元素） | 413 | 40 078 B | 18 222 B |
| 5 | 读取 `obj["name_of_student"]` | 1 | 32 B | 32 B |
| 5 | 读取 `int age = obj["age_of_student"]` | 0 | 0 B | 0 B |
| 6 | `as_string()`（50 字段对象） | 110 | 11 126 B | 4 080 B |
| 6 | `pretty()`（50 字段对象） | 62 | 10 568 B | 5 019 B |

### 4.1 这些数字意味着什么

1. **每个字段平均约 8 次分配**（813 / 100 ≈ 8.1）。原因是库的存储单元是
   `std::pair<std::string, std::string>`：key 一份字符串、value 一份字符串；而解析过程中
   每个 token 还要经过 `reader` 的字符缓冲、`readout()` 的整串拷贝、`decode_string()` 的
   再次解码，最后 `kvp` 又被复制进 `std::vector`。
2. **value 存的是「序列化文本」而不是结构化数据**。嵌套对象/数组在内部只是字符串，
   所以 `pretty()` 每遇到一个子对象都要重新 `parse` 一遍，再 `pretty`，复杂度被放大。
3. **字符串拼接没有预估容量**。`as_string()` 用 `result += encode_string(key) + ":" + value + ","`
   这种写法，每次 `+=` 的右值都是一次临时 `std::string` 构造（一次分配），50 个字段就是
   上百次分配；`pretty()` 更夸张，嵌套时还要 `std::string(pretty().c_str())` 再整体拷贝一次。
4. **按值传参照成的隐藏拷贝**。`jobject::parse(const std::string input)`、`operator==(jobject other)`、
   `proxy::operator[](const std::string key)` 等都在调用点复制一份 `std::string` 或 `jobject`。

### 4.2 结论：内存设计是否合理？

**部分合理，整体偏「用内存换实现简单」。**

- 合理的地方：接口极其轻量（`#include "json.h"` 即用）、实现只有两个文件、不依赖第三方；
  `vector<pair<string,string>>` 顺序存储，遍历时局部性不错；空容器/短字符串有 SSO 兜底。
- 不合理的地方：
  - **重复存储**：key 与 value 各一个 `std::string`，value 内部还是「再序列化」的文本，
    嵌套结构被反复拆解/重组（`pretty` 里 `parse` → `pretty` 的递归就是证据）。
  - **重复分配**：解析一个字段约 8 次堆分配，绝大部分是可避免的中间拷贝。
  - **无容量预估**：序列化路径的 `+=` 拼接是分配大户，且每次 `+=` 都可能触发扩容拷贝。

所以本次改造的方向不是重写数据结构（会破坏与课程/仓库其他代码的兼容性），而是**在不改 API
语义的前提下，把「可避免的拷贝与分配」去掉**。

## 5. 优化清单（共 6 类）

| # | 位置 | 优化前 | 优化后 | 收益 |
|---|---|---|---|---|
| 1 | `json.h` `parse` | `parse(const std::string input)` | `parse(const std::string &input)` | 省掉一次整串拷贝（课程示例项） |
| 2 | `json.h` `operator== / != / =` | `const json::jobject other` 按值 | `const json::jobject &other` | 比较/赋值不再复制整个对象 |
| 3 | `json.h` `proxy` / `const_proxy` / `operator[]` | `const std::string key` 按值 | `const std::string &key` | 每次下标访问少一次拷贝 |
| 4 | `json.h` + `json.cpp` 解析路径 | `entry.second = value.value; result += entry;` | `std::move(value.value)`、新增 `operator+=(kvp&&)` 并 `push_back(std::move(entry))` | 每个字段少 2~3 次 `std::string` 拷贝 |
| 5 | `json.cpp` 序列化路径 | `as_string()`/`pretty()`/`encode_string()`/`set_array()` 裸 `+=` 拼接 + 临时 `std::string` | 先累加总长度 `reserve()`，再逐段追加；`pretty()` 不再 `std::string(pretty().c_str())` 整体拷贝 | 分配次数大幅下降（见下） |
| 6 | `json.cpp` `jobject::set` | 构造局部 `kvp` 再 `push_back(entry)` | `data.push_back(kvp(key, value))` | 消除一次对象拷贝 |

`encode_string` 与 `set_array` 的典型改动：

```cpp
// 优化前：完全靠 += 自然扩容，且每段都构造临时 string
std::string result = "\"";
...
result += "\\"; result += *input;

// 优化后：先按原文长度 + 转义冗余一次性 reserve
std::string result;
result.reserve((input != NULL ? std::strlen(input) : 0) + 8);
result += '"';
```

`pretty()` 里对子对象的处理：

```cpp
// 优化前：多一次整串拷贝
result += std::string(json::parsing::tlws(json::jobject::parse(值).pretty(n + 1).c_str()));

// 优化后：子串直接追加
const std::string child = json::jobject::parse(值).pretty(n + 1);
result += json::parsing::tlws(child.c_str());
```

## 6. 优化后：内存数据对比

| 实验 | 场景 | 优化前 | 优化后 | 次数变化 | 字节变化 |
|---|---|---:|---:|---:|---:|
| 1 | 小 JSON | 10 / 448 B | 8 / 384 B | −20.0% | −14.3% |
| 2 | 10 字段 | 87 / 4 992 B | 57 / 4 032 B | −34.5% | −19.2% |
| 3 | 100 字段 | 813 / 52 878 B | 513 / 43 278 B | −36.9% | −18.2% |
| 4 | 100 元素数组 | 413 / 40 078 B | 213 / 33 678 B | −48.4% | −16.0% |
| 5 | 读取 string | 1 / 32 B | 1 / 32 B | 0% | 0% |
| 6 | `as_string()` | 110 / 11 126 B | 51 / 3 696 B | −53.6% | −66.8% |
| 6 | `pretty()` | 62 / 10 568 B | **1** / 2 496 B | **−98.4%** | −76.4% |

> `pretty()` 从 62 次分配降到 1 次：一次性 `reserve` 之后，整棵树的输出都写在同一块缓冲里，
> 不再为每个子对象/每个 `+=` 生成临时字符串。

## 7. 优化后：耗时对比（std::chrono，Release，取 3 次中位数）

| 用例 | 优化前 ns/op | 优化后 ns/op | 加速 |
|---|---:|---:|---:|
| parse_small（2 字段） | 1 572 | 1 358 | 1.16× |
| parse_object10 | 12 758 | 11 076 | 1.15× |
| parse_object100 | 147 141 | 132 598 | 1.11× |
| parse_array100 | 60 056 | 47 806 | 1.26× |
| as_string_50 | 12 003 | 6 661 | 1.80× |
| pretty_50 | 6 673 | 1 294 | **5.15×** |
| access_string | 159 | 125 | 1.27× |
| access_int | 124 | 107 | 1.16× |

规律很清楚：**序列化路径收益最大**（少一次整串拷贝 + 一次 `reserve` 就够），
解析路径收益有限——因为它受限于「每字段两次字符串存储 + 逐字符状态机」这个底层设计，
只能靠 move 语义削掉可避免的拷贝，想再快就得改数据结构了（那属于另一个量级的重构）。

## 8. 正确性保证

优化前后各构建一次，`verify.exe` 覆盖嵌套对象/数组、空容器、类型转换、写入删除、
往返序列化、非法输入等 104 行输出，**逐字节 diff 完全一致**：

```bat
build-opt\verify.exe  > verify_opt.txt
build-orig\verify.exe > verify_orig.txt
fc verify_opt.txt verify_orig.txt   :: 无差异
```

## 9. 收获

1. **先度量再动手**。没有 `AllocCounter`，很容易误以为瓶颈在 `parse` 的字符循环，实际
   分配大头在序列化路径的临时字符串与整串拷贝上。
2. **`reserve` 是性价比最高的一行优化**。不做结构改动，`pretty()` 分配次数就从 62 降到 1。
3. **move 语义要落到「值最终去哪」上**。`parse` 里解析出的 value 马上要进 `kvp` 再进 `vector`，
   沿途每次拷贝都是白给的；补一个 `operator+=(kvp&&)` 就能省掉。
4. **const 引用传参是基线要求**。`const std::string input` 这种写法在大字符串上直接多一次
   堆分配 + 内存拷贝，属于「不看代码也能查出来」的缺陷。
5. **优化必须可验证**。同一份 `verify.cpp` 在两个构建上跑，输出字节级一致，才敢说「只改性能
   不改语义」；否则改出来的「优化」很可能悄悄改变了行为。
6. **知道边界在哪**。序列化能快 5 倍，解析只能快 1.1~1.3 倍，因为后者的成本在「序列化字符串
   存储」这个设计决定里；要突破它就得换数据结构，而不是继续抠拷贝。
