#include <iostream>
#include <stdexcept>

#include "klist.h"
#include "kvector.h"

// ============================================================================
// C++ STL 练习：KVector<int> 与 KList<int> 的功能测试
// 编译：cl /EHsc /utf-8 kvector.cpp klist.cpp main.cpp /Fe:main.exe
// 或    g++ -std=c++11 -o main main.cpp kvector.cpp klist.cpp
// ============================================================================

namespace {

int g_pass = 0;
int g_fail = 0;

// 统一的检查函数：输出每项测试的结果并累计统计
void check(bool ok, const char* name) {
    if (ok) {
        ++g_pass;
        std::cout << "  [PASS] " << name << std::endl;
    } else {
        ++g_fail;
        std::cout << "  [FAIL] " << name << std::endl;
    }
}

void print_title(const char* title) {
    std::cout << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
    std::cout << title << std::endl;
    std::cout << "------------------------------------------------------------" << std::endl;
}

// 遍历 KVector 并打印全部元素（演示迭代器用法）
void print_vector(KVector<int>& vec) {
    std::cout << "  元素：";
    for (KVector<int>::Iterator it = vec.begin(); it != vec.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

// 遍历 KList 并打印全部元素（演示正向迭代器用法）
void print_list(KList<int>& list) {
    std::cout << "  元素：";
    for (KList<int>::Iterator it = list.begin(); it != list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;
}

// ---------------------------------------------------------------------------
// KVector 测试
// ---------------------------------------------------------------------------

void test_vector_empty() {
    print_title("[测试 1] KVector：空容器状态");
    KVector<int> vec;
    std::cout << "  size = " << vec.size() << ", empty = " << (vec.empty() ? "true" : "false") << std::endl;
    check(vec.size() == 0, "新建容器 size 为 0");
    check(vec.empty(), "新建容器 empty() 为 true");
    check(vec.begin() == vec.end(), "空容器 begin() == end()");
}

void test_vector_push_back() {
    print_title("[测试 2] KVector：push_back 插入与 at 访问");
    KVector<int> vec;
    for (int i = 1; i <= 5; ++i) {
        vec.push_back(i * 10);
    }
    print_vector(vec);
    std::cout << "  size = " << vec.size() << std::endl;
    check(vec.size() == 5, "插入 5 个元素后 size 为 5");
    check(vec.at(0) == 10, "at(0) == 10");
    check(vec.at(4) == 50, "at(4) == 50");
}

void test_vector_growth() {
    print_title("[测试 3] KVector：自动扩容（容量不足时翻倍）");
    KVector<int> vec;
    int last_capacity = 0;
    bool doubled = true;
    for (int i = 1; i <= 10; ++i) {
        vec.push_back(i);
        if (vec.capacity() != last_capacity) {
            std::cout << "  push 第 " << i << " 个元素后容量扩展为 " << vec.capacity() << std::endl;
            if (last_capacity != 0 && vec.capacity() != last_capacity * 2) {
                doubled = false;
            }
            last_capacity = vec.capacity();
        }
    }
    print_vector(vec);
    check(doubled, "每次扩容后的容量都是上一次的 2 倍");
    check(vec.size() == 10 && vec.at(9) == 10, "扩容后原有元素未丢失");
}

void test_vector_pop_back() {
    print_title("[测试 4] KVector：pop_back 删除与边界情况");
    KVector<int> vec;
    for (int i = 1; i <= 3; ++i) {
        vec.push_back(i);
    }
    vec.pop_back();
    std::cout << "  pop_back 一次后 size = " << vec.size() << "，容量仍为 " << vec.capacity() << std::endl;
    check(vec.size() == 2 && vec.at(1) == 2, "pop_back 后末尾元素被移除");

    vec.pop_back();
    vec.pop_back();
    check(vec.empty(), "全部弹出后容器为空");

    vec.pop_back(); // 空容器上继续 pop_back，不应崩溃
    check(vec.size() == 0, "空容器上 pop_back 不会出错");
}

void test_vector_out_of_range() {
    print_title("[测试 5] KVector：at 越界异常");
    KVector<int> vec;
    vec.push_back(1);
    bool caught = false;
    try {
        vec.at(1); // 下标从 0 开始，1 越界
    } catch (const std::out_of_range& e) {
        caught = true;
        std::cout << "  捕获异常：" << e.what() << std::endl;
    }
    check(caught, "越界访问 at 抛出 std::out_of_range");

    caught = false;
    try {
        vec.at(-1);
    } catch (const std::out_of_range&) {
        caught = true;
    }
    check(caught, "负下标访问 at 抛出 std::out_of_range");
}

void test_vector_iterator() {
    print_title("[测试 6] KVector：随机访问迭代器");
    KVector<int> vec;
    for (int i = 0; i < 5; ++i) {
        vec.push_back(i + 1);
    }
    KVector<int>::Iterator first = vec.begin();
    KVector<int>::Iterator last = vec.end();
    std::cout << "  end() - begin() = " << (last - first) << std::endl;
    std::cout << "  *(begin() + 2)  = " << *(first + 2) << std::endl;
    std::cout << "  begin()[3]      = " << first[3] << std::endl;
    check((last - first) == vec.size(), "迭代器相减得到元素个数");
    check(*(first + 2) == 3, "迭代器 + 偏移量可随机访问");
    check(first[3] == 4, "迭代器支持下标访问");
}

void test_vector_copy() {
    print_title("[测试 7] KVector：深拷贝（拷贝构造 / 赋值）");
    KVector<int> origin;
    origin.push_back(7);
    origin.push_back(8);

    KVector<int> copied(origin);
    copied.at(0) = 100; // 修改副本，原对象不应受影响
    check(origin.at(0) == 7, "拷贝构造后修改副本不影响原对象");

    KVector<int> assigned;
    assigned = origin;
    assigned.push_back(9);
    check(origin.size() == 2, "赋值后修改副本不影响原对象");
}

// ---------------------------------------------------------------------------
// KList 测试
// ---------------------------------------------------------------------------

void test_list_empty() {
    print_title("[测试 8] KList：空链表状态");
    KList<int> list;
    std::cout << "  size = " << list.size() << ", empty = " << (list.empty() ? "true" : "false") << std::endl;
    check(list.size() == 0, "新建链表 size 为 0");
    check(list.empty(), "新建链表 empty() 为 true");
    check(list.begin() == list.end(), "空链表 begin() == end()");
}

void test_list_push_front() {
    print_title("[测试 9] KList：push_front 头插与遍历");
    KList<int> list;
    for (int i = 1; i <= 3; ++i) {
        list.push_front(i);
    }
    print_list(list);
    check(list.size() == 3, "头插 3 次后 size 为 3");
    check(*(list.begin()) == 3, "最后插入的元素位于链表头部");

    int sum = 0;
    for (KList<int>::Iterator it = list.begin(); it != list.end(); ++it) {
        sum += *it;
    }
    std::cout << "  遍历求和：" << sum << std::endl;
    check(sum == 6, "迭代器遍历结果正确（3 + 2 + 1）");
}

void test_list_pop_front() {
    print_title("[测试 10] KList：pop_front 删除与边界情况");
    KList<int> list;
    list.push_front(2);
    list.push_front(1);
    list.pop_front();
    print_list(list);
    check(list.size() == 1 && *(list.begin()) == 2, "pop_front 删除头节点");

    list.pop_front();
    check(list.empty(), "全部弹出后链表为空");

    list.pop_front(); // 空链表上继续 pop_front，不应崩溃
    check(list.size() == 0, "空链表上 pop_front 不会出错");
}

void test_list_copy() {
    print_title("[测试 11] KList：深拷贝（拷贝构造 / 赋值）");
    KList<int> origin;
    origin.push_front(2);
    origin.push_front(1);

    KList<int> copied(origin);
    copied.pop_front();
    check(origin.size() == 2, "拷贝构造后修改副本不影响原对象");

    KList<int> assigned;
    assigned = origin;
    assigned.pop_front();
    check(origin.size() == 2 && assigned.size() == 1, "赋值后两个链表互相独立");
}

} // namespace

int main() {
    std::cout << "============================================================" << std::endl;
    std::cout << " C++ STL 练习：KVector<int> / KList<int> 功能测试" << std::endl;
    std::cout << "============================================================" << std::endl;

    // 1. KVector 测试
    test_vector_empty();
    test_vector_push_back();
    test_vector_growth();
    test_vector_pop_back();
    test_vector_out_of_range();
    test_vector_iterator();
    test_vector_copy();

    // 2. KList 测试
    test_list_empty();
    test_list_push_front();
    test_list_pop_front();
    test_list_copy();

    // 3. 汇总
    std::cout << std::endl;
    std::cout << "============================================================" << std::endl;
    std::cout << " 测试汇总：共 " << (g_pass + g_fail) << " 项，通过 " << g_pass
              << " 项，失败 " << g_fail << " 项" << std::endl;
    std::cout << "============================================================" << std::endl;
    return g_fail == 0 ? 0 : 1;
}
