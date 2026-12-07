# 22 种设计模式代码示例

每种模式一个独立示例，全部自写场景（未使用课件中的示例代码），在 `main()` 中按课件顺序依次调用。

## 目录结构

```
design-patterns/
├── CMakeLists.txt
├── main.cpp            # 依次调用 22 个 demo，打印分隔标题与汇总
├── demos.h             # 22 个 demoNN_xxx() 声明
└── patterns/
    ├── 01_singleton.cpp
    ├── 02_factory.cpp
    ├── ...
    └── 22_command.cpp
```

每个 `patterns/NN_*.cpp` 内部用匿名 namespace 定义参与者类，只对外暴露一个 `demoNN_xxx()` 函数，
避免 22 个示例之间出现符号冲突或类名冲突。

## 构建与运行

### CMake（推荐）

```bash
cmake -S design-patterns -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
./build/design_patterns
```

### 直接用 MSVC 命令行

```bat
call "F:\VisualStudio\VC\Auxiliary\Build\vcvars64.bat"
cd design-patterns
cl /nologo /O2 /EHsc /utf-8 /std:c++17 /W4 /MP /I. main.cpp patterns\*.cpp /Fe:design_patterns.exe
design_patterns.exe
```

> `/utf-8` 是必需的：源码注释和字符串里有中文，缺这个参数 MSVC 会按 GBK 代码页解析 UTF-8 字节，
> 导致后续代码被"吃掉"，报 `C2065` / `C1004` 之类的假错误。
> 运行时 `main()` 会调用 `SetConsoleOutputCP(CP_UTF8)`，保证控制台中文不乱码。

## 22 个模式一览

| # | 模式 | 示例场景 | 关键点 |
|---|------|----------|--------|
| 1 | 单例 Singleton | 全局音频混音器 | 局部静态变量实现，C++11 起线程安全；禁用拷贝构造与赋值 |
| 2 | 工厂 Factory | 物流：卡车 / 货轮 / 无人机 | 工厂返回抽象 `Transport*`，调用方不 new 具体类 |
| 3 | 观察者 Observer | 股票行情推送、看板与价格预警 | 主题持有 `Observer*` 列表，支持订阅 / 退订 / 广播 |
| 4 | 策略 Strategy | 通勤路线：步行 / 公交 / 单车 | `Navigator` 只依赖 `RouteStrategy` 接口，可运行时替换 |
| 5 | 状态 State | 自动售货机：待机→待选商品→出货中 | 每个状态一个类，迁移逻辑分散在各状态内部，避免巨型 switch |
| 6 | 访问者 Visitor | 停车场按车型计费 + 分类统计 | `accept()` + 双重分派；同一结构支持多种互不相关的操作 |
| 7 | 解释器 Interpreter | 布尔表达式 `(登录 and not 封禁)` | 递归下降解析成语法树，每个节点自己实现 `evaluate()` |
| 8 | 享元 Flyweight | 文档字符字形共享 | 内部状态（字体、字号）共享，外部状态（坐标）由调用方传入 |
| 9 | 中介者 Mediator | 聊天室转发消息 | 用户之间不互相持有，全部经 `ChatRoom` 转发，N² 依赖降为 N |
| 10 | 责任链 Chain | 差旅报销审批：组长→经理→总监→CEO | 每个节点判断权限，超出则 `setNext()` 转交 |
| 11 | 桥接 Bridge | 遥控器 × 家电 | 抽象（遥控器）与实现（设备）各一条继承线，2+2 个类覆盖 4 种组合 |
| 12 | 代理 Proxy | 图片懒加载 | 代理持有真实对象的指针，首次访问才创建，接口与真实对象一致 |
| 13 | 适配器 Adapter | 老式打印机接入新文档系统 | 转换接口与参数格式，让不兼容的旧类能配合新代码 |
| 14 | 装饰 Decorator | 咖啡加牛奶 / 摩卡 / 大杯 | 包装对象与被包装对象实现同一接口，可任意叠加 |
| 15 | 外观 Facade | 家庭影院一键观影 | 把灯光、幕布、投影、功放、播放器的顺序封装成一个 `watchMovie()` |
| 16 | 组合 Composite | 文件 / 目录树 | 叶子与容器实现同一接口，`size()` / `print()` 递归生效 |
| 17 | 建造者 Builder | 服务器配置（host/port/threads/tls/log） | 链式 `setXxx()` 返回 `*this`；`Director` 提供开发 / 生产预设 |
| 18 | 备忘录 Memento | 文本编辑器撤销 | `Memento` 对外只读，`History` 保存快照栈，`Editor` 负责存取 |
| 19 | 原型 Prototype | 怪物模板克隆 | `clone()` 深拷贝 `std::vector<std::string>`，改副本不影响原型 |
| 20 | 迭代器 Iterator | 书架遍历 | 自定义 `Iterator` 支持 `!=` / `++` / `*`，同时演示范围 for |
| 21 | 模板方法 Template Method | CSV / JSON 数据导出 | 父类 `exportData()` 固定骨架，子类只填 `open/writeRow/close` |
| 22 | 命令 Command | 智能家居：开灯 / 开音响 / 回家模式 | 命令对象封装接收者与参数，支持宏命令与逆序撤销 |

## 输出示例（节选）

```
[06] 访问者模式 Visitor —— 停车场计费与统计
    轿车 京A12345 20 元
    货车 京B88888 120 元（按吨位加价）
    自行车 京C00001 5 元
  合计停车费：145 元

[07] 解释器模式 Interpreter —— 布尔表达式求值
  变量表：登录=true 管理员=false 已验证=true 封禁=false
  表达式 (登录 and 已验证) => true
  表达式 (管理员 or 已验证) => true
  表达式 ((管理员 or 已验证) and (not 封禁)) => true
```

## 一个踩过的坑：中文标识符的词法分析

第 7 个示例最初把 `Lexer::next()` 写成 `std::isalnum(c)` 判断标识符字符，结果中文变量名
（`登录`、`管理员`……）都被切成空串，所有表达式恒为 `false`。

原因是 UTF-8 编码下每个汉字占 3 个字节、每字节都 ≥ `0x80`，而 `isalnum` 对它们返回 `false`。
修复方式是额外放行高位字节：

```cpp
static bool isIdentifierChar(unsigned char c)
{
    return std::isalnum(c) != 0 || c == '_' || c >= 0x80;
}
```

改完后 `(登录 and 已验证) => true`、`(管理员 or 已验证) => true` 等结果均正确。
这条经验同样适用于任何"按字节扫描 + 需要支持中文"的简单词法分析器。

## 说明

- 全部示例只用标准库（`<string>`、`<vector>`、`<memory>`、`<iostream>` 等），无第三方依赖。
- 每个示例都刻意做成"能跑出可见输出"的小程序，而不是纯类图，方便对照输出理解模式的作用。
- `main()` 末尾打印汇总，确认 22 个模式全部执行完毕。
