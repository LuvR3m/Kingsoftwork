#ifndef KLIST_H
#define KLIST_H

// ============================================================================
// KList：简化版单向链表（仅供学习，不使用标准库容器与智能指针）
// 设计要点：
//   1. 每个节点包含 value 与 next 指针，节点内存由 new / delete 手工管理；
//   2. 只支持头插 push_front 与头删 pop_front，操作均为 O(1)；
//   3. 迭代器为“正向迭代器”：只能 ++ 前进，不能随机访问；
//   4. 声明与实现分离：本头文件只放接口，实现在 klist.cpp 中完成，
//      文件末尾对 int 做显式实例化（作业仅以 int 为例）。
// ============================================================================

// 链表节点：保存 value 与指向下一个节点的 next 指针
template <typename T>
struct KListNode {
    T value;
    KListNode* next;

    KListNode(const T& v, KListNode* n) : value(v), next(n) {}
};

// 正向迭代器：内部保存当前节点指针，++ 表示移动到下一个节点
template <typename T>
class KListIterator {
public:
    KListIterator();
    explicit KListIterator(KListNode<T>* node);

    T& operator*() const;
    T* operator->() const;

    KListIterator& operator++();   // 前置 ++
    KListIterator operator++(int); // 后置 ++

    bool operator==(const KListIterator& other) const;
    bool operator!=(const KListIterator& other) const;

private:
    KListNode<T>* node_;
};

template <typename T>
class KList {
public:
    typedef KListIterator<T> Iterator;

    KList();
    KList(const KList& other);            // 深拷贝
    KList& operator=(const KList& other); // 深拷贝
    ~KList();

    void push_front(const T& value);
    void pop_front();

    int size() const;
    bool empty() const;

    Iterator begin();
    Iterator end(); // 末尾：空节点指针

private:
    void clear();                     // 释放全部节点
    void copy_from(const KList& other); // 按顺序复制其他链表的节点

    KListNode<T>* head_; // 头节点指针
    int size_;           // 节点个数
};

#endif // KLIST_H
