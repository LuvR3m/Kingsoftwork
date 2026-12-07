/*!
 * \file 22_command.cpp
 * \brief 命令模式：智能家居遥控（命令对象封装请求，支持撤销与宏命令）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace
{

// 接收者：灯
class Light
{
public:
    void on() { on_ = true; std::cout << "    灯：开\n"; }
    void off() { on_ = false; std::cout << "    灯：关\n"; }
    void dim(int level) { std::cout << "    灯：调到 " << level << "% 亮度\n"; }
    bool isOn() const { return on_; }

private:
    bool on_ = false;
};

// 接收者：音响
class Stereo
{
public:
    void on() { std::cout << "    音响：开机\n"; }
    void off() { std::cout << "    音响：关机\n"; }
    void setVolume(int volume) { std::cout << "    音响：音量 " << volume << "\n"; }
};

class Command
{
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string name() const = 0;
};

class LightOnCommand : public Command
{
public:
    explicit LightOnCommand(Light &light) : light_(light) {}
    void execute() override { light_.on(); }
    void undo() override { light_.off(); }
    std::string name() const override { return "开灯"; }

private:
    Light &light_;
};

class LightOffCommand : public Command
{
public:
    explicit LightOffCommand(Light &light) : light_(light) {}
    void execute() override { light_.off(); }
    void undo() override { light_.on(); }
    std::string name() const override { return "关灯"; }

private:
    Light &light_;
};

class StereoOnCommand : public Command
{
public:
    explicit StereoOnCommand(Stereo &stereo) : stereo_(stereo) {}
    void execute() override
    {
        stereo_.on();
        stereo_.setVolume(30);
    }
    void undo() override { stereo_.off(); }
    std::string name() const override { return "开音响并调音量"; }

private:
    Stereo &stereo_;
};

// 宏命令：把多条命令当成一条执行，撤销时逆序回滚
class MacroCommand : public Command
{
public:
    explicit MacroCommand(std::string name) : name_(std::move(name)) {}
    void add(std::unique_ptr<Command> command) { commands_.push_back(std::move(command)); }

    void execute() override
    {
        for (const auto &command : commands_)
        {
            command->execute();
        }
    }

    void undo() override
    {
        for (auto it = commands_.rbegin(); it != commands_.rend(); ++it)
        {
            (*it)->undo();
        }
    }

    std::string name() const override { return name_; }

private:
    std::string name_;
    std::vector<std::unique_ptr<Command>> commands_;
};

// 调用者：遥控器，记录最后一个命令用于撤销
class RemoteControl
{
public:
    void setCommand(std::unique_ptr<Command> command) { command_ = std::move(command); }

    void press()
    {
        if (!command_)
        {
            std::cout << "    未设置命令\n";
            return;
        }
        std::cout << "  执行：" << command_->name() << "\n";
        command_->execute();
    }

    void pressUndo()
    {
        if (!command_)
        {
            return;
        }
        std::cout << "  撤销：" << command_->name() << "\n";
        command_->undo();
    }

private:
    std::unique_ptr<Command> command_;
};

} // namespace

void demo22_command()
{
    std::cout << "\n[22] 命令模式 Command —— 智能家居遥控\n";

    Light light;
    Stereo stereo;
    RemoteControl remote;

    remote.setCommand(std::make_unique<LightOnCommand>(light));
    remote.press();
    remote.pressUndo();

    std::cout << "  宏命令（开灯 + 开音响）：\n";
    auto macro = std::make_unique<MacroCommand>("回家模式");
    macro->add(std::make_unique<LightOnCommand>(light));
    macro->add(std::make_unique<StereoOnCommand>(stereo));
    remote.setCommand(std::move(macro));
    remote.press();
    remote.pressUndo();

    std::cout << "  说明：请求被封装成对象，调用者不认识 Light/Stereo；同一套命令可做队列、日志、撤销。\n";
}
