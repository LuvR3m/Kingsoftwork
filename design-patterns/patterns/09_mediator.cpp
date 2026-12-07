/*!
 * \file 09_mediator.cpp
 * \brief 中介者模式：聊天室（用户之间不互相持有指针，全部通过聊天室转发）
 */

#include "demos.h"

#include <iostream>
#include <string>
#include <vector>

namespace
{

class ChatRoom;

class User
{
public:
    User(std::string name, ChatRoom *room) : name_(std::move(name)), room_(room) {}
    virtual ~User() = default;

    const std::string &name() const { return name_; }

    // 由中介者回调，收到别人发的消息
    virtual void receive(const std::string &from, const std::string &text) = 0;

    void send(const std::string &text);

private:
    std::string name_;
    ChatRoom *room_;
};

class ChatRoom
{
public:
    void join(User *user) { members_.push_back(user); }

    void broadcast(User *from, const std::string &text)
    {
        for (User *member : members_)
        {
            if (member != from)
            {
                member->receive(from->name(), text);
            }
        }
    }

private:
    std::vector<User *> members_;
};

void User::send(const std::string &text)
{
    std::cout << "  " << name_ << " 说：" << text << "\n";
    if (room_ != nullptr)
    {
        room_->broadcast(this, text);
    }
}

class Member : public User
{
public:
    using User::User;

    void receive(const std::string &from, const std::string &text) override
    {
        std::cout << "    -> " << name() << " 收到来自 " << from << " 的消息：" << text << "\n";
    }
};

// 一个特殊的成员：机器人，只统计消息条数
class Logger : public User
{
public:
    explicit Logger(ChatRoom *room) : User("日志机器人", room) {}

    void receive(const std::string &from, const std::string &) override
    {
        ++count_;
        std::cout << "    -> 日志机器人记录第 " << count_ << " 条消息（来自 " << from << "）\n";
    }

    int count() const { return count_; }

private:
    int count_ = 0;
};

} // namespace

void demo09_mediator()
{
    std::cout << "\n[09] 中介者模式 Mediator —— 聊天室消息转发\n";

    ChatRoom room;
    Member alice("Alice", &room);
    Member bob("Bob", &room);
    Logger logger(&room);

    room.join(&alice);
    room.join(&bob);
    room.join(&logger);

    alice.send("今晚八点开会");
    bob.send("收到");

    std::cout << "  日志机器人共记录 " << logger.count() << " 条消息\n";
    std::cout << "  说明：若没有中介者，N 个用户需要两两持有指针（N² 依赖），现在每人只知道聊天室。\n";
}
