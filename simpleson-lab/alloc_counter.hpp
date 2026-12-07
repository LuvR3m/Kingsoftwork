#ifndef ALLOC_COUNTER_HPP
#define ALLOC_COUNTER_HPP

// ============================================================================
// alloc_counter.hpp —— 堆内存分配计数器（配合 simpleson 内存分析实验使用）
//
// 原理：替换全局 operator new / operator delete，在每次分配/释放时记账。
//   1. 真实申请的内存 = 用户请求大小 + 16 字节头部（记录大小并保持 16 字节对齐）；
//   2. 统计总分配次数、总字节数、当前占用、峰值占用、释放次数，用于观察
//      “一次解析 / 一次序列化到底在哪里申请了内存、申请了多少”；
//   3. reset() 清零后只统计区间内的行为，report() 输出一行摘要。
//
// 注意：替换函数属于“全局替换”，一个程序里只能有一份定义，因此本头文件
//       应当只被“主程序”包含一次（json.cpp 不包含它，但同样会被统计）。
// ============================================================================

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <new>

namespace alloc_detail {

struct AllocStats {
    long long allocCount; // 累计分配次数
    long long freeCount;  // 累计释放次数
    long long allocBytes; // 累计申请字节数（用户请求大小）
    long long liveBytes;  // 当前仍占用的字节数
    long long peakBytes;  // 峰值占用字节数
};

inline AllocStats g_stats = {0, 0, 0, 0, 0};

const std::size_t kHeader = 16; // 头部预留 16 字节：存大小 + 保证对齐

inline void* allocate(std::size_t size) {
    void* raw = std::malloc(size + kHeader);
    if (raw == 0) {
        throw std::bad_alloc();
    }
    void* user = static_cast<char*>(raw) + kHeader;
    *static_cast<std::size_t*>(raw) = size; // 记录原始请求大小

    ++g_stats.allocCount;
    g_stats.allocBytes += static_cast<long long>(size);
    g_stats.liveBytes += static_cast<long long>(size);
    if (g_stats.liveBytes > g_stats.peakBytes) {
        g_stats.peakBytes = g_stats.liveBytes;
    }
    return user;
}

inline void release(void* user) noexcept {
    if (user == 0) {
        return;
    }
    void* raw = static_cast<char*>(user) - kHeader;
    const std::size_t size = *static_cast<std::size_t*>(raw);
    ++g_stats.freeCount;
    g_stats.liveBytes -= static_cast<long long>(size);
    std::free(raw);
}

} // namespace alloc_detail

// 统计口径：把 std::string、std::vector 等容器的每一次堆申请都算进来
inline void* operator new(std::size_t size) {
    return alloc_detail::allocate(size);
}

inline void* operator new[](std::size_t size) {
    return alloc_detail::allocate(size);
}

inline void operator delete(void* p) noexcept {
    alloc_detail::release(p);
}

inline void operator delete[](void* p) noexcept {
    alloc_detail::release(p);
}

inline void operator delete(void* p, std::size_t) noexcept {
    alloc_detail::release(p);
}

inline void operator delete[](void* p, std::size_t) noexcept {
    alloc_detail::release(p);
}

class AllocCounter {
public:
    // 清零统计，只统计 reset() 之后的分配
    static void reset() {
        alloc_detail::g_stats = alloc_detail::AllocStats{0, 0, 0, 0, 0};
    }

    // 输出一段摘要：实验名 + 分配次数 + 总字节 + 峰值 + 结束时残留
    static void report(const char* label) {
        const alloc_detail::AllocStats& s = alloc_detail::g_stats;
        std::printf("[AllocCounter] %-28s 分配 %6lld 次 / %8lld B | 释放 %6lld 次 | 峰值 %8lld B | 残留 %6lld B\n",
                    label, s.allocCount, s.allocBytes, s.freeCount, s.peakBytes, s.liveBytes);
    }

    static const alloc_detail::AllocStats& stats() {
        return alloc_detail::g_stats;
    }
};

#endif // ALLOC_COUNTER_HPP
