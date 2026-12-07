/*!
 * \file 05_state.cpp
 * \brief 状态模式：自动售货机（每个状态自己决定如何响应事件并切到下一个状态）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>

namespace
{

class VendingMachine;

class State
{
public:
    virtual ~State() = default;
    virtual std::string name() const = 0;
    virtual void insertCoin(VendingMachine &machine) = 0;
    virtual void selectItem(VendingMachine &machine) = 0;
    virtual void dispense(VendingMachine &machine) = 0;
};

class VendingMachine
{
public:
    explicit VendingMachine(int stock) : stock_(stock) {}

    void setState(std::unique_ptr<State> state) { state_ = std::move(state); }
    State *state() const { return state_.get(); }

    int stock() const { return stock_; }
    void takeOne() { --stock_; }

    void insertCoin()
    {
        std::cout << "  [售货机] 投入硬币\n";
        state_->insertCoin(*this);
    }

    void selectItem()
    {
        std::cout << "  [售货机] 按下商品按钮\n";
        state_->selectItem(*this);
    }

    void dispense()
    {
        std::cout << "  [售货机] 请求出货\n";
        state_->dispense(*this);
    }

    void showState() const { std::cout << "  当前状态：" << state_->name() << "，库存 " << stock_ << "\n"; }

private:
    std::unique_ptr<State> state_;
    int stock_;
};

class IdleState : public State
{
public:
    std::string name() const override { return "待机"; }
    void insertCoin(VendingMachine &machine) override;
    void selectItem(VendingMachine &) override { std::cout << "    待机状态下不能选商品，请先投币\n"; }
    void dispense(VendingMachine &) override { std::cout << "    待机状态下没有可出的货\n"; }
};

class ReadyState : public State
{
public:
    std::string name() const override { return "待选商品"; }
    void insertCoin(VendingMachine &) override { std::cout << "    已经投过币了，重复投入会被退回\n"; }
    void selectItem(VendingMachine &machine) override;
    void dispense(VendingMachine &) override { std::cout << "    还没选商品\n"; }
};

class DispensingState : public State
{
public:
    std::string name() const override { return "出货中"; }
    void insertCoin(VendingMachine &) override { std::cout << "    出货中，请稍后\n"; }
    void selectItem(VendingMachine &) override { std::cout << "    出货中，请稍后\n"; }
    void dispense(VendingMachine &machine) override;
};

void IdleState::insertCoin(VendingMachine &machine)
{
    machine.setState(std::make_unique<ReadyState>());
    std::cout << "    -> 切到「待选商品」\n";
}

void ReadyState::selectItem(VendingMachine &machine)
{
    if (machine.stock() <= 0)
    {
        std::cout << "    库存不足，退币\n";
        machine.setState(std::make_unique<IdleState>());
        std::cout << "    -> 切回「待机」\n";
        return;
    }
    machine.setState(std::make_unique<DispensingState>());
    std::cout << "    -> 切到「出货中」\n";
}

void DispensingState::dispense(VendingMachine &machine)
{
    machine.takeOne();
    std::cout << "    出货完成，剩余库存 " << machine.stock() << "\n";
    machine.setState(std::make_unique<IdleState>());
    std::cout << "    -> 切回「待机」\n";
}

} // namespace

void demo05_state()
{
    std::cout << "\n[05] 状态模式 State —— 自动售货机\n";

    VendingMachine machine(1);
    machine.setState(std::make_unique<IdleState>());
    machine.showState();

    machine.selectItem(); // 待机时非法操作
    machine.insertCoin(); // 待机 -> 待选商品
    machine.showState();

    machine.selectItem(); // 待选商品 -> 出货中
    machine.showState();

    machine.dispense();   // 出货 -> 待机
    machine.showState();

    // 演示库存耗尽：再买一次
    machine.insertCoin();
    machine.selectItem();

    std::cout << "  说明：状态迁移写在各个状态类内部，VendingMachine 只负责转发事件。\n";
}
