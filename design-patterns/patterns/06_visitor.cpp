/*!
 * \file 06_visitor.cpp
 * \brief 访问者模式：停车场计费（对不同类型的车辆做双重分派，新增计费方式不改元素类）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace
{

class Car;
class Truck;
class Bike;

class Visitor
{
public:
    virtual ~Visitor() = default;
    virtual void visit(const Car &car) = 0;
    virtual void visit(const Truck &truck) = 0;
    virtual void visit(const Bike &bike) = 0;
    virtual std::string name() const = 0;
};

class Vehicle
{
public:
    explicit Vehicle(std::string plate) : plate_(std::move(plate)) {}
    virtual ~Vehicle() = default;
    virtual void accept(Visitor &visitor) const = 0;
    const std::string &plate() const { return plate_; }

private:
    std::string plate_;
};

class Car : public Vehicle
{
public:
    explicit Car(const std::string &plate) : Vehicle(plate) {}
    void accept(Visitor &visitor) const override { visitor.visit(*this); }
};

class Truck : public Vehicle
{
public:
    explicit Truck(const std::string &plate, double tons) : Vehicle(plate), tons_(tons) {}
    void accept(Visitor &visitor) const override { visitor.visit(*this); }
    double tons() const { return tons_; }

private:
    double tons_;
};

class Bike : public Vehicle
{
public:
    explicit Bike(const std::string &plate) : Vehicle(plate) {}
    void accept(Visitor &visitor) const override { visitor.visit(*this); }
};

// 访问者 1：按车型收费
class FeeVisitor : public Visitor
{
public:
    std::string name() const override { return "计费"; }
    void visit(const Car &car) override
    {
        total_ += 20.0;
        std::cout << "    轿车 " << car.plate() << " 20 元\n";
    }
    void visit(const Truck &truck) override
    {
        const double fee = 60.0 + truck.tons() * 5.0;
        total_ += fee;
        std::cout << "    货车 " << truck.plate() << " " << fee << " 元（按吨位加价）\n";
    }
    void visit(const Bike &bike) override
    {
        total_ += 5.0;
        std::cout << "    自行车 " << bike.plate() << " 5 元\n";
    }
    double total() const { return total_; }

private:
    double total_ = 0.0;
};

// 访问者 2：只做统计，不需要改任何车辆类
class CountVisitor : public Visitor
{
public:
    std::string name() const override { return "统计"; }
    void visit(const Car &) override { ++cars_; }
    void visit(const Truck &) override { ++trucks_; }
    void visit(const Bike &) override { ++bikes_; }
    void report() const
    {
        std::cout << "    轿车 " << cars_ << " 辆，货车 " << trucks_ << " 辆，自行车 " << bikes_ << " 辆\n";
    }

private:
    int cars_ = 0;
    int trucks_ = 0;
    int bikes_ = 0;
};

} // namespace

void demo06_visitor()
{
    std::cout << "\n[06] 访问者模式 Visitor —— 停车场计费与统计\n";

    std::vector<std::unique_ptr<Vehicle>> vehicles;
    vehicles.push_back(std::make_unique<Car>("京A12345"));
    vehicles.push_back(std::make_unique<Truck>("京B88888", 12.0));
    vehicles.push_back(std::make_unique<Bike>("京C00001"));

    FeeVisitor fee;
    CountVisitor counter;
    for (const auto &vehicle : vehicles)
    {
        vehicle->accept(fee);
        vehicle->accept(counter);
    }

    std::cout << "  合计停车费：" << fee.total() << " 元\n";
    counter.report();
    std::cout << "  说明：accept + visit 完成双重分派；新增「月卡折扣」只需再加一个 Visitor。\n";
}
