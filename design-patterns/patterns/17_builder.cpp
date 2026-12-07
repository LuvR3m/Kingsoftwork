/*!
 * \file 17_builder.cpp
 * \brief 建造者模式：服务器配置构建（分步设置 + 指挥者预设两套模板）
 */

#include "demos.h"

#include <iostream>
#include <string>
#include <utility>

namespace
{

// 产品：不可变风格的配置对象
class ServerConfig
{
public:
    ServerConfig(std::string host, int port, int threads, bool tls, std::string logLevel)
        : host_(std::move(host)), port_(port), threads_(threads), tls_(tls), logLevel_(std::move(logLevel)) {}

    void print() const
    {
        std::cout << "    host=" << host_ << " port=" << port_ << " threads=" << threads_
                  << " tls=" << std::boolalpha << tls_ << " log=" << logLevel_ << "\n";
    }

private:
    std::string host_;
    int port_;
    int threads_;
    bool tls_;
    std::string logLevel_;
};

// 建造者：链式调用，每一步只设置一个可选参数
class ServerBuilder
{
public:
    explicit ServerBuilder(std::string host) : host_(std::move(host)) {}

    ServerBuilder &port(int value)
    {
        port_ = value;
        return *this;
    }

    ServerBuilder &threads(int value)
    {
        threads_ = value;
        return *this;
    }

    ServerBuilder &tls(bool value)
    {
        tls_ = value;
        return *this;
    }

    ServerBuilder &logLevel(const std::string &value)
    {
        logLevel_ = value;
        return *this;
    }

    ServerConfig build() const { return ServerConfig(host_, port_, threads_, tls_, logLevel_); }

private:
    std::string host_;
    int port_ = 8080;
    int threads_ = 4;
    bool tls_ = false;
    std::string logLevel_ = "info";
};

// 指挥者：把常见的组合封装成预设
class ConfigDirector
{
public:
    static ServerConfig developmentConfig()
    {
        return ServerBuilder("127.0.0.1").port(8000).threads(2).tls(false).logLevel("debug").build();
    }

    static ServerConfig productionConfig()
    {
        return ServerBuilder("0.0.0.0").port(443).threads(32).tls(true).logLevel("warn").build();
    }
};

} // namespace

void demo17_builder()
{
    std::cout << "\n[17] 建造者模式 Builder —— 服务器配置\n";

    std::cout << "  手动分步构建：\n";
    const ServerConfig custom = ServerBuilder("10.0.0.8").port(9000).threads(8).tls(true).logLevel("info").build();
    custom.print();

    std::cout << "  指挥者预设 - 开发环境：\n";
    ConfigDirector::developmentConfig().print();

    std::cout << "  指挥者预设 - 生产环境：\n";
    ConfigDirector::productionConfig().print();

    std::cout << "  说明：参数很多且可选时，建造者避免了「一长串构造函数重载 + 布尔参数含义不明」。\n";
}
