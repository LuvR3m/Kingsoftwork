/*!
 * \file 12_proxy.cpp
 * \brief 代理模式：图片懒加载与访问计数（代理与真实对象实现同一接口）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace
{

class Image
{
public:
    virtual ~Image() = default;
    virtual void display() = 0;
    virtual std::string name() const = 0;
};

class RealImage : public Image
{
public:
    explicit RealImage(std::string file) : file_(std::move(file))
    {
        std::cout << "    [磁盘] 读取文件 " << file_ << "（耗时 200ms，只在第一次发生）\n";
    }

    void display() override { std::cout << "    显示 " << file_ << "\n"; }
    std::string name() const override { return file_; }

private:
    std::string file_;
};

// 代理：缓存真实对象、记录访问次数
class ImageProxy : public Image
{
public:
    explicit ImageProxy(std::string file) : file_(std::move(file)) {}

    void display() override
    {
        ++views_;
        if (!real_)
        {
            real_ = std::make_unique<RealImage>(file_);
        }
        real_->display();
    }

    std::string name() const override { return file_; }
    int views() const { return views_; }

private:
    std::string file_;
    std::unique_ptr<RealImage> real_;
    int views_ = 0;
};

} // namespace

void demo12_proxy()
{
    std::cout << "\n[12] 代理模式 Proxy —— 图片懒加载\n";

    ImageProxy proxy("cover.png");
    std::cout << "  第一次显示：\n";
    proxy.display();
    std::cout << "  第二次显示：\n";
    proxy.display();
    std::cout << "  第三次显示：\n";
    proxy.display();

    std::cout << "  " << proxy.name() << " 共被显示 " << proxy.views() << " 次，真实图片对象只创建 1 个\n";
    std::cout << "  说明：代理控制访问（懒加载/计数/权限/远程），对调用方仍是同一个 Image 接口。\n";
}
