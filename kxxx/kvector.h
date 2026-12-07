#ifndef KVECTOR_H
#define KVECTOR_H

// ============================================================================
// KVector：简化版动态数组（仅供学习，不使用任何标准库容器）
// 设计要点：
//   1. 内部用 data_ 指针 + size_ + capacity_ 维护一段由 new[] 申请的连续内存；
//   2. 容量不足时按当前容量的 2 倍扩容，保证 push_back 的均摊复杂度为 O(1)；
//   3. 声明与实现分离：本头文件只放接口，实现在 kvector.cpp 中完成，
//      文件末尾对 int 做显式实例化（作业仅以 int 为例）。
// ============================================================================

// 随机访问迭代器：对元素指针的轻量封装，支持 * -> ++ -- += -= + - [] 比较
template <typename T>
class KVectorIterator {
public:
    KVectorIterator();
    explicit KVectorIterator(T* ptr);

    T& operator*() const;
    T* operator->() const;

    KVectorIterator& operator++();
    KVectorIterator operator++(int);
    KVectorIterator& operator--();
    KVectorIterator operator--(int);

    KVectorIterator& operator+=(int n);
    KVectorIterator& operator-=(int n);
    KVectorIterator operator+(int n) const;
    KVectorIterator operator-(int n) const;
    int operator-(const KVectorIterator& other) const;

    T& operator[](int n) const;

    bool operator==(const KVectorIterator& other) const;
    bool operator!=(const KVectorIterator& other) const;
    bool operator<(const KVectorIterator& other) const;
    bool operator<=(const KVectorIterator& other) const;
    bool operator>(const KVectorIterator& other) const;
    bool operator>=(const KVectorIterator& other) const;

private:
    T* ptr_;
};

template <typename T>
class KVector {
public:
    typedef KVectorIterator<T> Iterator;

    KVector();
    KVector(const KVector& other);            // 深拷贝
    KVector& operator=(const KVector& other); // 深拷贝
    ~KVector();

    void push_back(const T& value);
    void pop_back();

    int size() const;
    int capacity() const;
    bool empty() const;

    T& at(int index); // 越界时抛出 std::out_of_range

    Iterator begin();
    Iterator end();

private:
    // 确保容量至少为 need，不足则翻倍扩容
    void ensure_capacity(int need);

    T* data_;    // 指向动态数组首元素
    int size_;   // 当前元素个数
    int capacity_; // 当前已申请的空间大小
};

#endif // KVECTOR_H
