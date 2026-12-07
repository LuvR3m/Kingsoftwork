/*!
 * \file 03_observer.cpp
 * \brief 观察者模式：股票行情推送（主题持有观察者列表，价格变化时统一通知）
 */

#include "demos.h"

#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace
{

class Observer
{
public:
    virtual ~Observer() = default;
    virtual void onPriceChanged(const std::string &symbol, double price) = 0;
    virtual std::string name() const = 0;
};

class Subject
{
public:
    virtual ~Subject() = default;
    virtual void attach(std::shared_ptr<Observer> observer) = 0;
    virtual void detach(const std::shared_ptr<Observer> &observer) = 0;
    virtual void notify() = 0;
};

class StockTicker : public Subject
{
public:
    explicit StockTicker(std::string symbol) : symbol_(std::move(symbol)) {}

    void attach(std::shared_ptr<Observer> observer) override
    {
        observers_.push_back(std::move(observer));
    }

    void detach(const std::shared_ptr<Observer> &observer) override
    {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), observer), observers_.end());
    }

    void notify() override
    {
        for (const auto &observer : observers_)
        {
            observer->onPriceChanged(symbol_, price_);
        }
    }

    void setPrice(double price)
    {
        price_ = price;
        std::cout << "  [行情] " << symbol_ << " 最新价 " << price_ << " 元\n";
        notify();
    }

private:
    std::string symbol_;
    double price_ = 0.0;
    std::vector<std::shared_ptr<Observer>> observers_;
};

class PriceBoard : public Observer
{
public:
    explicit PriceBoard(std::string name) : name_(std::move(name)) {}
    void onPriceChanged(const std::string &symbol, double price) override
    {
        std::cout << "    <看板 " << name_ << "> 刷新 " << symbol << "：" << price << "\n";
    }
    std::string name() const override { return name_; }

private:
    std::string name_;
};

class AlertService : public Observer
{
public:
    explicit AlertService(double threshold) : threshold_(threshold) {}
    void onPriceChanged(const std::string &symbol, double price) override
    {
        if (price > threshold_)
        {
            std::cout << "    <预警> " << symbol << " 突破 " << threshold_ << "，当前 " << price << "\n";
        }
    }
    std::string name() const override { return "预警服务"; }

private:
    double threshold_;
};

} // namespace

void demo03_observer()
{
    std::cout << "\n[03] 观察者模式 Observer —— 股票行情推送\n";

    StockTicker ticker("600519");
    auto boardA = std::make_shared<PriceBoard>("A");
    auto boardB = std::make_shared<PriceBoard>("B");
    auto alert = std::make_shared<AlertService>(1700.0);

    ticker.attach(boardA);
    ticker.attach(boardB);
    ticker.attach(alert);

    ticker.setPrice(1680.0);
    std::cout << "  -- 看板 B 退订 --\n";
    ticker.detach(boardB);
    ticker.setPrice(1725.0);

    std::cout << "  说明：主题只管广播，观察者各自决定如何响应，两者互不知晓具体类型。\n";
}
