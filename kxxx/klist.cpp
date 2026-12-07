#include "klist.h"

// ============================================================================
// 迭代器实现
// ============================================================================

template <typename T>
KListIterator<T>::KListIterator() : node_(0) {}

template <typename T>
KListIterator<T>::KListIterator(KListNode<T>* node) : node_(node) {}

template <typename T>
T& KListIterator<T>::operator*() const {
    return node_->value; // 解引用取当前节点的值
}

template <typename T>
T* KListIterator<T>::operator->() const {
    return &(node_->value);
}

template <typename T>
KListIterator<T>& KListIterator<T>::operator++() {
    node_ = node_->next; // 沿 next 指针前进一个节点
    return *this;
}

template <typename T>
KListIterator<T> KListIterator<T>::operator++(int) {
    KListIterator<T> old(*this);
    node_ = node_->next;
    return old;
}

template <typename T>
bool KListIterator<T>::operator==(const KListIterator& other) const {
    return node_ == other.node_;
}

template <typename T>
bool KListIterator<T>::operator!=(const KListIterator& other) const {
    return node_ != other.node_;
}

// ============================================================================
// KList 实现
// ============================================================================

template <typename T>
KList<T>::KList() : head_(0), size_(0) {}

template <typename T>
KList<T>::KList(const KList& other) : head_(0), size_(0) {
    copy_from(other); // 深拷贝：重新申请节点，不共享内存
}

template <typename T>
KList<T>& KList<T>::operator=(const KList& other) {
    if (this == &other) {
        return *this;
    }
    clear();          // 先释放自身旧节点
    copy_from(other); // 再按顺序复制其他链表
    return *this;
}

template <typename T>
KList<T>::~KList() {
    clear(); // 析构时释放所有节点，避免内存泄漏
}

template <typename T>
void KList<T>::clear() {
    while (head_ != 0) {
        pop_front(); // 逐个删除，pop_front 会同步维护 size_
    }
    size_ = 0;
}

template <typename T>
void KList<T>::copy_from(const KList& other) {
    KListNode<T>* tail = 0;
    for (KListNode<T>* p = other.head_; p != 0; p = p->next) {
        KListNode<T>* node = new KListNode<T>(p->value, 0);
        if (tail == 0) {
            head_ = node; // 第一个节点作为新的头
        } else {
            tail->next = node; // 其余节点接到尾部，保持顺序一致
        }
        tail = node;
        ++size_;
    }
}

template <typename T>
void KList<T>::push_front(const T& value) {
    KListNode<T>* node = new KListNode<T>(value, head_); // 新节点指向原头节点
    head_ = node;
    ++size_;
}

template <typename T>
void KList<T>::pop_front() {
    if (head_ == 0) {
        return; // 空链表时直接忽略
    }
    KListNode<T>* old = head_;
    head_ = head_->next;
    delete old; // 释放被删除的节点
    --size_;
}

template <typename T>
int KList<T>::size() const {
    return size_;
}

template <typename T>
bool KList<T>::empty() const {
    return size_ == 0;
}

template <typename T>
KListIterator<T> KList<T>::begin() {
    return Iterator(head_);
}

template <typename T>
KListIterator<T> KList<T>::end() {
    return Iterator(0); // 尾后迭代器统一用空节点表示
}

// ============================================================================
// 显式实例化：作业只以 int 为例，模板实现在 .cpp 中通过显式实例化提供
// ============================================================================
template class KListIterator<int>;
template class KList<int>;
