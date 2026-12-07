/*!
 * \file 11_bridge.cpp
 * \brief 桥接模式：遥控器 × 家电（抽象与实现各自独立扩展，两个维度互不影响）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>

namespace
{

// 实现维度：设备
class Device
{
public:
    virtual ~Device() = default;
    virtual std::string name() const = 0;
    virtual bool isOn() const = 0;
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual void setVolume(int volume) = 0;
    virtual int volume() const = 0;
};

class Tv : public Device
{
public:
    std::string name() const override { return "电视"; }
    bool isOn() const override { return on_; }
    void turnOn() override { on_ = true; }
    void turnOff() override { on_ = false; }
    void setVolume(int volume) override { volume_ = volume; }
    int volume() const override { return volume_; }

private:
    bool on_ = false;
    int volume_ = 20;
};

class Radio : public Device
{
public:
    std::string name() const override { return "收音机"; }
    bool isOn() const override { return on_; }
    void turnOn() override { on_ = true; }
    void turnOff() override { on_ = false; }
    void setVolume(int volume) override { volume_ = volume; }
    int volume() const override { return volume_; }

private:
    bool on_ = false;
    int volume_ = 10;
};

// 抽象维度：遥控器，持有设备指针（桥）
class RemoteControl
{
public:
    explicit RemoteControl(std::shared_ptr<Device> device) : device_(std::move(device)) {}
    virtual ~RemoteControl() = default;

    void togglePower()
    {
        if (device_->isOn())
        {
            device_->turnOff();
            std::cout << "    " << device_->name() << " 已关闭\n";
        }
        else
        {
            device_->turnOn();
            std::cout << "    " << device_->name() << " 已开启\n";
        }
    }

    void volumeUp()
    {
        device_->setVolume(device_->volume() + 5);
        std::cout << "    " << device_->name() << " 音量 " << device_->volume() << "\n";
    }

protected:
    std::shared_ptr<Device> device_;
};

// 扩展抽象：带静音键的高级遥控器
class AdvancedRemote : public RemoteControl
{
public:
    using RemoteControl::RemoteControl;

    void mute()
    {
        device_->setVolume(0);
        std::cout << "    " << device_->name() << " 静音（上一档已记录）\n";
    }
};

} // namespace

void demo11_bridge()
{
    std::cout << "\n[11] 桥接模式 Bridge —— 遥控器与家电二维扩展\n";

    std::shared_ptr<Device> tv = std::make_shared<Tv>();
    std::shared_ptr<Device> radio = std::make_shared<Radio>();

    RemoteControl basicTv(tv);
    std::cout << "  普通遥控器操作电视：\n";
    basicTv.togglePower();
    basicTv.volumeUp();

    AdvancedRemote advancedRadio(radio);
    std::cout << "  高级遥控器操作收音机：\n";
    advancedRadio.togglePower();
    advancedRadio.volumeUp();
    advancedRadio.mute();

    std::cout << "  说明：遥控器 2 种 × 设备 2 种 = 4 种组合，但只需 2+2 个类，而非 4 个类。\n";
}
