/*!
 * \file 01_singleton.cpp
 * \brief 单例模式：全局音频混音器（懒汉式 + 局部静态，C++11 起线程安全）
 */

#include "demos.h"

#include <iostream>

namespace
{

class AudioMixer
{
public:
    static AudioMixer &instance()
    {
        // 局部静态对象：第一次调用时构造，C++11 起由标准保证线程安全
        static AudioMixer mixer;
        return mixer;
    }

    void setVolume(int volume)
    {
        volume_ = volume;
        ++changes_;
    }

    int volume() const { return volume_; }
    int changes() const { return changes_; }

    AudioMixer(const AudioMixer &) = delete;
    AudioMixer &operator=(const AudioMixer &) = delete;

private:
    AudioMixer() = default;

    int volume_ = 50;
    int changes_ = 0;
};

} // namespace

void demo01_singleton()
{
    std::cout << "\n[01] 单例模式 Singleton —— 全局音频混音器\n";

    AudioMixer &first = AudioMixer::instance();
    AudioMixer &second = AudioMixer::instance();

    first.setVolume(70);
    second.setVolume(85);

    std::cout << "  两次取到的实例是否同一对象：" << std::boolalpha << (&first == &second) << "\n";
    std::cout << "  通过 second 读到 volume = " << second.volume()
              << "，累计修改次数 = " << first.changes() << "\n";
    std::cout << "  说明：构造与拷贝被禁用，全局只有一份状态。\n";
}
