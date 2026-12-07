/*!
 * \file 04_strategy.cpp
 * \brief 策略模式：出行路线规划（算法族可互换，调用方运行时选择）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>

namespace
{

class RouteStrategy
{
public:
    virtual ~RouteStrategy() = default;
    virtual std::string name() const = 0;
    virtual int minutes(int distanceKm) const = 0;
    virtual int costYuan(int distanceKm) const = 0;
};

class WalkRoute : public RouteStrategy
{
public:
    std::string name() const override { return "步行"; }
    int minutes(int distanceKm) const override { return distanceKm * 12; }
    int costYuan(int) const override { return 0; }
};

class BusRoute : public RouteStrategy
{
public:
    std::string name() const override { return "公交"; }
    int minutes(int distanceKm) const override { return distanceKm * 4 + 10; }
    int costYuan(int) const override { return 2; }
};

class BikeRoute : public RouteStrategy
{
public:
    std::string name() const override { return "共享单车"; }
    int minutes(int distanceKm) const override { return distanceKm * 5; }
    int costYuan(int distanceKm) const override { return distanceKm > 3 ? 3 : 1; }
};

// 上下文：持有策略，不关心算法细节
class Navigator
{
public:
    void setStrategy(std::unique_ptr<RouteStrategy> strategy) { strategy_ = std::move(strategy); }

    void plan(int distanceKm, int budgetMinutes) const
    {
        if (!strategy_)
        {
            std::cout << "    尚未选择出行方式\n";
            return;
        }
        const int minutes = strategy_->minutes(distanceKm);
        const int cost = strategy_->costYuan(distanceKm);
        std::cout << "    " << strategy_->name() << "：" << minutes << " 分钟 / " << cost << " 元";
        std::cout << (minutes <= budgetMinutes ? "  （可接受）" : "  （超时）") << "\n";
    }

private:
    std::unique_ptr<RouteStrategy> strategy_;
};

} // namespace

void demo04_strategy()
{
    std::cout << "\n[04] 策略模式 Strategy —— 4 公里通勤，预算 40 分钟\n";

    Navigator navigator;
    navigator.setStrategy(std::make_unique<WalkRoute>());
    navigator.plan(4, 40);

    navigator.setStrategy(std::make_unique<BusRoute>());
    navigator.plan(4, 40);

    navigator.setStrategy(std::make_unique<BikeRoute>());
    navigator.plan(4, 40);

    std::cout << "  说明：Navigator 只依赖 RouteStrategy 抽象，新增打车/地铁无需改动它。\n";
}
