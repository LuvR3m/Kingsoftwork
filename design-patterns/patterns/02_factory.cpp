/*!
 * \file 02_factory.cpp
 * \brief 工厂模式：物流运输（工厂方法 + 具体工厂，调用方只依赖抽象接口）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace
{

// 产品接口
class Transport
{
public:
    virtual ~Transport() = default;
    virtual std::string name() const = 0;
    virtual std::string deliver(const std::string &cargo) const = 0;
};

class Truck : public Transport
{
public:
    std::string name() const override { return "卡车"; }
    std::string deliver(const std::string &cargo) const override
    {
        return "陆运 " + name() + " 运输「" + cargo + "」，预计 8 小时到达";
    }
};

class CargoShip : public Transport
{
public:
    std::string name() const override { return "货轮"; }
    std::string deliver(const std::string &cargo) const override
    {
        return "海运 " + name() + " 运输「" + cargo + "」，预计 6 天到达";
    }
};

class Drone : public Transport
{
public:
    std::string name() const override { return "无人机"; }
    std::string deliver(const std::string &cargo) const override
    {
        return "空运 " + name() + " 运输「" + cargo + "」，预计 2 小时到达";
    }
};

// 工厂接口：每种运输方式对应一个具体工厂
class TransportFactory
{
public:
    virtual ~TransportFactory() = default;
    virtual std::unique_ptr<Transport> create() const = 0;
    virtual std::string name() const = 0;
};

class TruckFactory : public TransportFactory
{
public:
    std::unique_ptr<Transport> create() const override { return std::make_unique<Truck>(); }
    std::string name() const override { return "卡车工厂"; }
};

class ShipFactory : public TransportFactory
{
public:
    std::unique_ptr<Transport> create() const override { return std::make_unique<CargoShip>(); }
    std::string name() const override { return "货轮工厂"; }
};

class DroneFactory : public TransportFactory
{
public:
    std::unique_ptr<Transport> create() const override { return std::make_unique<Drone>(); }
    std::string name() const override { return "无人机工厂"; }
};

} // namespace

void demo02_factory()
{
    std::cout << "\n[02] 工厂模式 Factory —— 按运力需求选择运输方式\n";

    std::vector<std::unique_ptr<TransportFactory>> factories;
    factories.push_back(std::make_unique<TruckFactory>());
    factories.push_back(std::make_unique<ShipFactory>());
    factories.push_back(std::make_unique<DroneFactory>());

    for (const auto &factory : factories)
    {
        // 调用方不知道具体类名，只通过抽象接口拿产品
        std::unique_ptr<Transport> transport = factory->create();
        std::cout << "  " << factory->name() << " -> " << transport->deliver("急救药品") << "\n";
    }

    std::cout << "  说明：新增运输方式只需加一个产品类 + 一个工厂类，扩展时不改调用方代码。\n";
}
