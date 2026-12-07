/*!
 * \file 14_decorator.cpp
 * \brief 装饰模式：咖啡加料（运行时叠加能力，价格与描述自动累加）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace
{

class Beverage
{
public:
    virtual ~Beverage() = default;
    virtual std::string description() const = 0;
    virtual double cost() const = 0;
};

class Espresso : public Beverage
{
public:
    std::string description() const override { return "浓缩咖啡"; }
    double cost() const override { return 18.0; }
};

class Americano : public Beverage
{
public:
    std::string description() const override { return "美式咖啡"; }
    double cost() const override { return 22.0; }
};

// 装饰器基类：持有一个 Beverage，并保持同一接口
class CondimentDecorator : public Beverage
{
public:
    explicit CondimentDecorator(std::unique_ptr<Beverage> beverage) : beverage_(std::move(beverage)) {}

protected:
    std::unique_ptr<Beverage> beverage_;
};

class Milk : public CondimentDecorator
{
public:
    using CondimentDecorator::CondimentDecorator;
    std::string description() const override { return beverage_->description() + " + 牛奶"; }
    double cost() const override { return beverage_->cost() + 4.0; }
};

class Mocha : public CondimentDecorator
{
public:
    using CondimentDecorator::CondimentDecorator;
    std::string description() const override { return beverage_->description() + " + 摩卡糖浆"; }
    double cost() const override { return beverage_->cost() + 6.5; }
};

class Whip : public CondimentDecorator
{
public:
    using CondimentDecorator::CondimentDecorator;
    std::string description() const override { return beverage_->description() + " + 鲜奶油"; }
    double cost() const override { return beverage_->cost() + 5.0; }
};

// 可选：大杯，也是装饰器，但改的是「杯型」这个维度
class LargeSize : public CondimentDecorator
{
public:
    using CondimentDecorator::CondimentDecorator;
    std::string description() const override { return beverage_->description() + "（大杯）"; }
    double cost() const override { return beverage_->cost() * 1.2; }
};

} // namespace

void demo14_decorator()
{
    std::cout << "\n[14] 装饰模式 Decorator —— 咖啡加料\n";

    std::unique_ptr<Beverage> first = std::make_unique<Espresso>();
    first = std::make_unique<Milk>(std::move(first));
    first = std::make_unique<Mocha>(std::move(first));
    std::cout << "  " << first->description() << "  " << first->cost() << " 元\n";

    std::unique_ptr<Beverage> second = std::make_unique<Americano>();
    second = std::make_unique<Whip>(std::move(second));
    second = std::make_unique<Mocha>(std::move(second));
    second = std::make_unique<LargeSize>(std::move(second));
    std::cout << "  " << second->description() << "  " << second->cost() << " 元\n";

    std::cout << "  说明：加料/杯型都是包装对象，组合自由；不必为「大杯摩卡奶油美式」新建子类。\n";
}
