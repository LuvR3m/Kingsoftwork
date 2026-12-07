#include "kvector.h"

#include <stdexcept> // std::out_of_range：at() 越界时抛出

// ============================================================================
// 迭代器实现
// ============================================================================

template <typename T>
KVectorIterator<T>::KVectorIterator() : ptr_(0) {}

template <typename T>
KVectorIterator<T>::KVectorIterator(T* ptr) : ptr_(ptr) {}

template <typename T>
T& KVectorIterator<T>::operator*() const {
    return *ptr_; // 解引用得到元素本身（可读可写）
}

template <typename T>
T* KVectorIterator<T>::operator->() const {
    return ptr_;
}

template <typename T>
KVectorIterator<T>& KVectorIterator<T>::operator++() {
    ++ptr_;
    return *this;
}

template <typename T>
KVectorIterator<T> KVectorIterator<T>::operator++(int) {
    KVectorIterator<T> old(*this);
    ++ptr_;
    return old;
}

template <typename T>
KVectorIterator<T>& KVectorIterator<T>::operator--() {
    --ptr_;
    return *this;
}

template <typename T>
KVectorIterator<T> KVectorIterator<T>::operator--(int) {
    KVectorIterator<T> old(*this);
    --ptr_;
    return old;
}

template <typename T>
KVectorIterator<T>& KVectorIterator<T>::operator+=(int n) {
    ptr_ += n; // 随机访问：直接指针算术
    return *this;
}

template <typename T>
KVectorIterator<T>& KVectorIterator<T>::operator-=(int n) {
    ptr_ -= n;
    return *this;
}

template <typename T>
KVectorIterator<T> KVectorIterator<T>::operator+(int n) const {
    return KVectorIterator<T>(ptr_ + n);
}

template <typename T>
KVectorIterator<T> KVectorIterator<T>::operator-(int n) const {
    return KVectorIterator<T>(ptr_ - n);
}

template <typename T>
int KVectorIterator<T>::operator-(const KVectorIterator& other) const {
    return static_cast<int>(ptr_ - other.ptr_); // 两个迭代器相减得到下标距离
}

template <typename T>
T& KVectorIterator<T>::operator[](int n) const {
    return ptr_[n];
}

template <typename T>
bool KVectorIterator<T>::operator==(const KVectorIterator& other) const {
    return ptr_ == other.ptr_;
}

template <typename T>
bool KVectorIterator<T>::operator!=(const KVectorIterator& other) const {
    return ptr_ != other.ptr_;
}

template <typename T>
bool KVectorIterator<T>::operator<(const KVectorIterator& other) const {
    return ptr_ < other.ptr_;
}

template <typename T>
bool KVectorIterator<T>::operator<=(const KVectorIterator& other) const {
    return ptr_ <= other.ptr_;
}

template <typename T>
bool KVectorIterator<T>::operator>(const KVectorIterator& other) const {
    return ptr_ > other.ptr_;
}

template <typename T>
bool KVectorIterator<T>::operator>=(const KVectorIterator& other) const {
    return ptr_ >= other.ptr_;
}

// ============================================================================
// KVector 实现
// ============================================================================

template <typename T>
KVector<T>::KVector() : data_(0), size_(0), capacity_(0) {}

template <typename T>
KVector<T>::KVector(const KVector& other) : data_(0), size_(0), capacity_(0) {
    if (other.size_ > 0) {
        data_ = new T[other.size_]; // 深拷贝：申请独立内存
        for (int i = 0; i < other.size_; ++i) {
            data_[i] = other.data_[i];
        }
        size_ = other.size_;
        capacity_ = other.size_;
    }
}

template <typename T>
KVector<T>& KVector<T>::operator=(const KVector& other) {
    if (this == &other) {
        return *this; // 自赋值保护
    }
    // 先申请新内存再释放旧内存，避免异常时丢失数据指针
    T* new_data = 0;
    if (other.size_ > 0) {
        new_data = new T[other.size_];
        for (int i = 0; i < other.size_; ++i) {
            new_data[i] = other.data_[i];
        }
    }
    delete[] data_;
    data_ = new_data;
    size_ = other.size_;
    capacity_ = other.size_;
    return *this;
}

template <typename T>
KVector<T>::~KVector() {
    delete[] data_; // 析构时释放动态数组
    data_ = 0;
    size_ = 0;
    capacity_ = 0;
}

template <typename T>
void KVector<T>::ensure_capacity(int need) {
    if (need <= capacity_) {
        return;
    }
    // 扩容策略：容量从 1 开始，每次翻倍，直到装得下 need 个元素
    int new_capacity = (capacity_ == 0) ? 1 : capacity_;
    while (new_capacity < need) {
        new_capacity *= 2;
    }
    T* new_data = new T[new_capacity];
    for (int i = 0; i < size_; ++i) {
        new_data[i] = data_[i]; // 搬移已有元素
    }
    delete[] data_; // 释放旧内存，避免泄漏
    data_ = new_data;
    capacity_ = new_capacity;
}

template <typename T>
void KVector<T>::push_back(const T& value) {
    ensure_capacity(size_ + 1); // 空间不足则先扩容
    data_[size_] = value;
    ++size_;
}

template <typename T>
void KVector<T>::pop_back() {
    if (size_ == 0) {
        return; // 空容器时直接忽略，不做非法访问
    }
    --size_; // 逻辑上移除最后一个元素，容量保持不变
}

template <typename T>
int KVector<T>::size() const {
    return size_;
}

template <typename T>
int KVector<T>::capacity() const {
    return capacity_;
}

template <typename T>
bool KVector<T>::empty() const {
    return size_ == 0;
}

template <typename T>
T& KVector<T>::at(int index) {
    if (index < 0 || index >= size_) {
        throw std::out_of_range("KVector::at: index out of range");
    }
    return data_[index];
}

template <typename T>
KVectorIterator<T> KVector<T>::begin() {
    return Iterator(data_);
}

template <typename T>
KVectorIterator<T> KVector<T>::end() {
    // data_ 为空时 end() 与 begin() 相等，空容器也能安全使用范围 for 风格的遍历
    return Iterator(data_ ? data_ + size_ : data_);
}

// ============================================================================
// 显式实例化：作业只以 int 为例，模板实现在 .cpp 中通过显式实例化提供
// ============================================================================
template class KVectorIterator<int>;
template class KVector<int>;
