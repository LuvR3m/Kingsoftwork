#include <iostream>
#include <string>

#include "json.h"

#ifdef _WIN32
#include <windows.h>
#endif

// ============================================================================
// 任务 1：第一次使用 simpleson —— 完成一次完整的 解析 → 读取 → 序列化
// ============================================================================

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001); // 让控制台按 UTF-8 显示中文
#endif

    // ---------------- 1. 解析 JSON ----------------
    std::string input = R"({
        "name": "张三",
        "age": 22,
        "university": "清华大学",
        "scores": [95, 88, 92],
        "graduated": false
    })";

    std::cout << "===== JSON 解析演示 =====" << std::endl;
    std::cout << "输入 JSON: " << input << std::endl;
    std::cout << std::endl;

    json::jobject obj = json::jobject::parse(input.c_str());

    // ---------------- 2. 读取值 ----------------
    std::string name = obj["name"];   // 隐式转换为 std::string
    int age = obj["age"];             // 隐式转换为 int

    std::cout << "姓名: " << name << std::endl;
    std::cout << "年龄: " << age << std::endl;

    // ---------------- 3. 修改值 ----------------
    obj["age"] = 23;
    obj["graduated"].set_boolean(true); // 布尔值必须用 set_boolean，不能用 = true

    // ---------------- 4. 序列化输出 ----------------
    std::cout << std::endl;
    std::cout << "修改后的 JSON: " << std::endl;
    std::cout << obj.pretty() << std::endl;

    // ---------------- 5. 构建新 JSON ----------------
    json::jobject newObj;
    newObj["project"] = "performance lab";
    newObj["version"] = 1;
    newObj["ready"].set_boolean(true);

    std::cout << std::endl;
    std::cout << "新建的 JSON: " << newObj.as_string() << std::endl;

    return 0;
}
