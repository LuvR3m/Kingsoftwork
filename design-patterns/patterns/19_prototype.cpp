/*!
 * \file 19_prototype.cpp
 * \brief 原型模式：怪物模板克隆（原型注册表 + 深拷贝 clone，避免重复初始化开销）
 */

#include "demos.h"

#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace
{

class Monster
{
public:
    Monster(std::string name, int hp, std::vector<std::string> skills)
        : name_(std::move(name)), hp_(hp), skills_(std::move(skills)) {}

    virtual ~Monster() = default;

    // 关键：clone 返回深拷贝的新对象，复制的是原型而不是引用
    virtual std::unique_ptr<Monster> clone() const = 0;

    void addSkill(const std::string &skill) { skills_.push_back(skill); }

    void print() const
    {
        std::cout << "    " << name_ << " (HP " << hp_ << ") 技能：";
        for (std::size_t i = 0; i < skills_.size(); ++i)
        {
            std::cout << (i == 0 ? "" : "、") << skills_[i];
        }
        std::cout << "\n";
    }

    const std::string &name() const { return name_; }

protected:
    std::string name_;
    int hp_;
    std::vector<std::string> skills_;
};

class Skeleton : public Monster
{
public:
    Skeleton() : Monster("骷髅兵", 60, {"挥砍"}) {}
    std::unique_ptr<Monster> clone() const override { return std::make_unique<Skeleton>(*this); }
};

class Dragon : public Monster
{
public:
    Dragon() : Monster("幼龙", 300, {"喷火", "尾击"}) {}
    std::unique_ptr<Monster> clone() const override { return std::make_unique<Dragon>(*this); }
};

// 原型注册表：按名字存放可克隆的样板
class MonsterRegistry
{
public:
    void registerPrototype(const std::string &key, std::unique_ptr<Monster> prototype)
    {
        prototypes_[key] = std::move(prototype);
    }

    std::unique_ptr<Monster> create(const std::string &key) const
    {
        const auto it = prototypes_.find(key);
        if (it == prototypes_.end())
        {
            return nullptr;
        }
        return it->second->clone();
    }

private:
    std::map<std::string, std::unique_ptr<Monster>> prototypes_;
};

} // namespace

void demo19_prototype()
{
    std::cout << "\n[19] 原型模式 Prototype —— 怪物模板克隆\n";

    MonsterRegistry registry;
    registry.registerPrototype("skeleton", std::make_unique<Skeleton>());
    registry.registerPrototype("dragon", std::make_unique<Dragon>());

    std::unique_ptr<Monster> first = registry.create("skeleton");
    std::unique_ptr<Monster> second = registry.create("skeleton");
    second->addSkill("盾牌格挡"); // 只改副本，不影响原型与第一个副本

    std::unique_ptr<Monster> boss = registry.create("dragon");

    std::cout << "  克隆结果：\n";
    first->print();
    second->print();
    boss->print();

    const std::unique_ptr<Monster> fresh = registry.create("skeleton");
    std::cout << "  再克隆一个未被修改的骷髅：\n";
    fresh->print();

    std::cout << "  说明：clone 深拷贝 skills 容器；修改副本不会污染原型——这正是原型与引用的区别。\n";
}
