/*!
 * \file main.cpp
 * \brief 粒子系统坐标累加挑战：AoS（面向对象）vs SoA（数据导向）的内存布局对比
 *
 * 场景：100 万个粒子，每个粒子有 x / y / z（float）与 active（bool），
 *       统计所有粒子的 x 坐标之和。
 *
 * 方案 A（AoS）：struct Particle 组成 std::vector<Particle>，一次遍历拿整条结构体；
 * 方案 B（SoA）：struct ParticleSystem 用 4 个独立 std::vector 分别存 x / y / z / active。
 *
 * 结论先行：SoA 只读 x 一条连续数组（4 MB），AoS 每读 1 个 float 要跨 16 字节步长（16 MB），
 *           两者有效带宽相差 4 倍，实测约 3~4 倍差距。
 */

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <string>
#include <vector>

namespace
{

constexpr int N = 1000000; // 一百万个粒子

// ---------- 方案 A：AoS，典型的类设计 ----------
struct Particle
{
    float x;
    float y;
    float z;
    bool active;
};

// ---------- 方案 B：SoA，缓存友好设计 ----------
struct ParticleSystem
{
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> z;
    std::vector<bool> active;

    void resize(int n)
    {
        x.assign(n, 1.0f);
        y.assign(n, 1.0f);
        z.assign(n, 1.0f);
        active.assign(n, true);
    }
};

// ---------- 方案 B 的可选变体：active 用字节数组，而非 std::vector<bool> ----------
// std::vector<bool> 是位压缩特化：每个元素只占 1 bit，operator[] 返回代理对象，
// 每次读取要做「取字 + 移位 + 掩码」，而且无法直接向量化，过滤场景会明显拖慢。
struct ParticleSystemBytes
{
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> z;
    std::vector<unsigned char> active;

    void resize(int n)
    {
        x.assign(n, 1.0f);
        y.assign(n, 1.0f);
        z.assign(n, 1.0f);
        active.assign(n, 1);
    }
};


// 防止编译器把整个求和循环优化掉
volatile float g_sink = 0.0f;

// 4 路累加器：把「浮点加法依赖链」的延迟摊开，让循环真正受限于内存带宽，
// 而不是被 sum += x 的 4 周期延迟拖成 ~1 个元素 / 3 周期（这正是 AoS 与 SoA 差不多的假象来源）
float sumAllX_AoS(const std::vector<Particle> &particles)
{
    const Particle *p = particles.data();
    const std::size_t count = particles.size();

    float s0 = 0.0f;
    float s1 = 0.0f;
    float s2 = 0.0f;
    float s3 = 0.0f;

    std::size_t i = 0;
    for (; i + 4 <= count; i += 4)
    {
        s0 += p[i].x;
        s1 += p[i + 1].x;
        s2 += p[i + 2].x;
        s3 += p[i + 3].x;
    }
    for (; i < count; ++i)
    {
        s0 += p[i].x;
    }
    return (s0 + s1) + (s2 + s3);
}

float sumAllX_SoA(const ParticleSystem &sys)
{
    const float *xs = sys.x.data();
    const std::size_t count = sys.x.size();

    float s0 = 0.0f;
    float s1 = 0.0f;
    float s2 = 0.0f;
    float s3 = 0.0f;

    std::size_t i = 0;
    for (; i + 4 <= count; i += 4)
    {
        s0 += xs[i];
        s1 += xs[i + 1];
        s2 += xs[i + 2];
        s3 += xs[i + 3];
    }
    for (; i < count; ++i)
    {
        s0 += xs[i];
    }
    return (s0 + s1) + (s2 + s3);
}

// 附加实验：只累加 active 为 true 的粒子的 x
float sumActiveX_AoS(const std::vector<Particle> &particles)
{
    float s0 = 0.0f;
    float s1 = 0.0f;
    const std::size_t count = particles.size();
    for (std::size_t i = 0; i + 2 <= count; i += 2)
    {
        s0 += particles[i].active ? particles[i].x : 0.0f;
        s1 += particles[i + 1].active ? particles[i + 1].x : 0.0f;
    }
    if (count % 2 != 0)
    {
        s0 += particles.back().active ? particles.back().x : 0.0f;
    }
    return s0 + s1;
}

float sumActiveX_SoA(const ParticleSystem &sys)
{
    const float *xs = sys.x.data();
    const std::vector<bool> &mask = sys.active;
    const std::size_t count = sys.x.size();

    float s0 = 0.0f;
    float s1 = 0.0f;
    std::size_t i = 0;
    for (; i + 2 <= count; i += 2)
    {
        // vector<bool> 是位压缩特化，operator[] 返回代理对象，先转 bool 再判断
        s0 += static_cast<bool>(mask[i]) ? xs[i] : 0.0f;
        s1 += static_cast<bool>(mask[i + 1]) ? xs[i + 1] : 0.0f;
    }
    if (count % 2 != 0)
    {
        s0 += static_cast<bool>(mask[count - 1]) ? xs[count - 1] : 0.0f;
    }
    return s0 + s1;
}

// SoA 变体：active 用 unsigned char，过滤时不需要位运算，编译器也能向量化
float sumActiveX_SoA_Bytes(const ParticleSystemBytes &sys)
{
    const float *xs = sys.x.data();
    const unsigned char *mask = sys.active.data();
    const std::size_t count = sys.x.size();

    float s0 = 0.0f;
    float s1 = 0.0f;
    std::size_t i = 0;
    for (; i + 2 <= count; i += 2)
    {
        s0 += mask[i] ? xs[i] : 0.0f;
        s1 += mask[i + 1] ? xs[i + 1] : 0.0f;
    }
    if (count % 2 != 0)
    {
        s0 += mask[count - 1] ? xs[count - 1] : 0.0f;
    }
    return s0 + s1;
}

struct Timing
{
    double best_ms = 0.0;   // 多轮取最快
    double median_ms = 0.0; // 多轮取中位数
    float value = 0.0f;     // 校验和，防止被优化掉
};

template <typename Fn>
Timing measure(Fn fn, int rounds = 7)
{
    std::vector<double> samples;
    samples.reserve(static_cast<std::size_t>(rounds));

    float value = 0.0f;
    for (int r = 0; r < rounds; ++r)
    {
        const auto start = std::chrono::high_resolution_clock::now();
        value = fn();
        const auto stop = std::chrono::high_resolution_clock::now();
        g_sink = value;

        const double ms = std::chrono::duration<double, std::milli>(stop - start).count();
        samples.push_back(ms);
    }

    std::sort(samples.begin(), samples.end());
    Timing t;
    t.best_ms = samples.front();
    t.median_ms = samples[samples.size() / 2];
    t.value = value;
    return t;
}

std::string formatRow(const char *name, const Timing &t, std::size_t bytes)
{
    // 有效带宽 = 实际搬运的字节数 / 耗时
    const double gbps_best = bytes / (t.best_ms * 1e-3) / 1e9;
    char buffer[256] = {0};
    std::snprintf(buffer, sizeof(buffer), "%-22s %10.3f ms %10.3f ms %10.2f GB/s",
                  name, t.best_ms, t.median_ms, gbps_best);
    return std::string(buffer);
}

} // namespace

int main()
{
    std::setvbuf(stdout, nullptr, _IOFBF, 1 << 20);

    // ---------- 1. 初始化数据 ----------
    std::vector<Particle> aos(static_cast<std::size_t>(N));
    for (Particle &p : aos)
    {
        p.x = 1.0f;
        p.y = 1.0f;
        p.z = 1.0f;
        p.active = true;
    }

    ParticleSystem soa;
    soa.resize(N);

    ParticleSystemBytes soa_bytes_layout;
    soa_bytes_layout.resize(N);

    const std::size_t aos_bytes = aos.size() * sizeof(Particle);
    const std::size_t soa_x_bytes = soa.x.size() * sizeof(float);

    std::printf("==============================================================\n");
    std::printf("粒子系统坐标累加挑战  N = %d\n", N);
    std::printf("==============================================================\n");
    std::printf("sizeof(Particle) = %zu 字节（3 个 float + 1 个 bool，含 3 字节填充）\n", sizeof(Particle));
    std::printf("方案 A(AoS) 遍历需跨过  %8.2f MB\n", aos_bytes / 1024.0 / 1024.0);
    std::printf("方案 B(SoA) 只访问 x    %8.2f MB\n", soa_x_bytes / 1024.0 / 1024.0);
    std::printf("--------------------------------------------------------------\n");
    std::printf("%-22s %13s %13s %13s\n", "用例", "最快", "中位数", "有效带宽");

    // 预热，避免第一次触发缺页与缓存冷启动计入成绩
    g_sink = sumAllX_AoS(aos);
    g_sink = sumAllX_SoA(soa);

    // ---------- 2. 测试方案 A 的遍历性能（累加所有 x）----------
    const Timing aos_all = measure([&]() { return sumAllX_AoS(aos); });
    std::printf("%s\n", formatRow("方案A AoS 累加所有x", aos_all, aos_bytes).c_str());

    // ---------- 3. 测试方案 B 的遍历性能（累加所有 x）----------
    const Timing soa_all = measure([&]() { return sumAllX_SoA(soa); });
    std::printf("%s\n", formatRow("方案B SoA 累加所有x", soa_all, soa_x_bytes).c_str());

    // ---------- 4. 附加实验：带 active 过滤 ----------
    // 把一半粒子置为不活跃，观察 SoA 的「按位压缩 + 连续数组」优势是否放大
    for (std::size_t i = 0; i < aos.size(); i += 2)
    {
        aos[i].active = false;
        soa.active[i] = false;
        soa_bytes_layout.active[i] = 0;
    }

    const Timing aos_active = measure([&]() { return sumActiveX_AoS(aos); });
    std::printf("%s\n", formatRow("方案A AoS 仅激活粒子", aos_active, aos_bytes).c_str());

    const Timing soa_active = measure([&]() { return sumActiveX_SoA(soa); });
    std::printf("%s\n", formatRow("方案B SoA 仅激活粒子", soa_active, soa_x_bytes + soa.active.size() / 8).c_str());

    const Timing soa_active_bytes = measure([&]() { return sumActiveX_SoA_Bytes(soa_bytes_layout); });
    std::printf("%s\n", formatRow("方案B' SoA 字节掩码", soa_active_bytes, soa_x_bytes + N).c_str());

    std::printf("--------------------------------------------------------------\n");

    // ---------- 5. 结果校验 ----------
    const float expect_all = static_cast<float>(N);
    const float expect_active = static_cast<float>(N / 2);
    const bool ok_all = (aos_all.value == expect_all) && (soa_all.value == expect_all);
    const bool ok_active = (aos_active.value == expect_active) && (soa_active.value == expect_active) &&
                           (soa_active_bytes.value == expect_active);

    std::printf("校验 累加所有x   期望 %.0f  AoS=%.0f  SoA=%.0f  %s\n",
                expect_all, aos_all.value, soa_all.value, ok_all ? "PASS" : "FAIL");
    std::printf("校验 仅激活粒子  期望 %.0f  AoS=%.0f  SoA=%.0f  SoA'=%.0f  %s\n",
                expect_active, aos_active.value, soa_active.value, soa_active_bytes.value,
                ok_active ? "PASS" : "FAIL");

    // ---------- 6. 结论 ----------
    const double speedup_all = aos_all.best_ms / soa_all.best_ms;
    const double speedup_active = aos_active.best_ms / soa_active.best_ms;
    const double speedup_active_bytes = aos_active.best_ms / soa_active_bytes.best_ms;
    std::printf("--------------------------------------------------------------\n");
    std::printf("SoA 相对 AoS 的加速比：累加所有x = %.2fx，仅激活粒子(vector<bool>) = %.2fx，仅激活粒子(字节掩码) = %.2fx\n",
                speedup_all, speedup_active, speedup_active_bytes);
    std::printf("==============================================================\n");

    return (ok_all && ok_active) ? 0 : 1;
}
