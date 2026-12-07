/*!
 * \file 16_composite.cpp
 * \brief 组合模式：文件目录树（文件与目录统一当作「节点」处理，递归计算大小与打印）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace
{

class Node
{
public:
    explicit Node(std::string name) : name_(std::move(name)) {}
    virtual ~Node() = default;

    const std::string &name() const { return name_; }
    virtual long long size() const = 0;
    virtual void print(int depth) const = 0;

protected:
    std::string name_;
};

class File : public Node
{
public:
    File(std::string name, long long bytes) : Node(std::move(name)), bytes_(bytes) {}

    long long size() const override { return bytes_; }

    void print(int depth) const override
    {
        std::cout << std::string(static_cast<std::size_t>(depth) * 2, ' ') << "- " << name_
                  << "  (" << bytes_ << " B)\n";
    }

private:
    long long bytes_;
};

class Directory : public Node
{
public:
    explicit Directory(std::string name) : Node(std::move(name)) {}

    void add(std::unique_ptr<Node> child) { children_.push_back(std::move(child)); }

    long long size() const override
    {
        long long total = 0;
        for (const auto &child : children_)
        {
            total += child->size();
        }
        return total;
    }

    void print(int depth) const override
    {
        std::cout << std::string(static_cast<std::size_t>(depth) * 2, ' ') << "+ " << name_
                  << "/  (" << size() << " B)\n";
        for (const auto &child : children_)
        {
            child->print(depth + 1);
        }
    }

private:
    std::vector<std::unique_ptr<Node>> children_;
};

} // namespace

void demo16_composite()
{
    std::cout << "\n[16] 组合模式 Composite —— 文件目录树\n";

    auto root = std::make_unique<Directory>("project");

    auto src = std::make_unique<Directory>("src");
    src->add(std::make_unique<File>("main.cpp", 2048));
    src->add(std::make_unique<File>("util.cpp", 1536));

    auto include = std::make_unique<Directory>("include");
    include->add(std::make_unique<File>("util.h", 512));

    root->add(std::move(src));
    root->add(std::move(include));
    root->add(std::make_unique<File>("README.md", 3072));

    root->print(0);
    std::cout << "  整棵树总大小：" << root->size() << " B\n";
    std::cout << "  说明：File 与 Directory 都实现 Node 接口，调用方对两者一视同仁（size/print 递归生效）。\n";
}
