/*!
 * \file 10_chain.cpp
 * \brief 责任链模式：报销审批（金额超过当前审批人额度就交给下一位）
 */

#include "demos.h"

#include <iostream>
#include <memory>
#include <string>

namespace
{

class Approver
{
public:
    virtual ~Approver() = default;

    void setNext(std::shared_ptr<Approver> next) { next_ = std::move(next); }

    // 模板方法式的处理入口：能批就批，批不了往后传
    void handle(const std::string &applicant, int amount)
    {
        if (amount <= limit_)
        {
            std::cout << "    " << title_ << " 批准了 " << applicant << " 的 " << amount << " 元报销\n";
            return;
        }
        if (next_)
        {
            std::cout << "    " << title_ << " 权限不足（上限 " << limit_ << "），转交上级\n";
            next_->handle(applicant, amount);
            return;
        }
        std::cout << "    无人能批准 " << amount << " 元的报销，流程终止\n";
    }

protected:
    Approver(std::string title, int limit) : title_(std::move(title)), limit_(limit) {}

private:
    std::string title_;
    int limit_;
    std::shared_ptr<Approver> next_;
};

class TeamLead : public Approver
{
public:
    TeamLead() : Approver("组长", 1000) {}
};

class Manager : public Approver
{
public:
    Manager() : Approver("部门经理", 5000) {}
};

class Director : public Approver
{
public:
    Director() : Approver("总监", 20000) {}
};

class Ceo : public Approver
{
public:
    Ceo() : Approver("CEO", 1000000) {}
};

} // namespace

void demo10_chain()
{
    std::cout << "\n[10] 责任链模式 Chain of Responsibility —— 差旅报销审批\n";

    auto lead = std::make_shared<TeamLead>();
    auto manager = std::make_shared<Manager>();
    auto director = std::make_shared<Director>();
    auto ceo = std::make_shared<Ceo>();

    lead->setNext(manager);
    manager->setNext(director);
    director->setNext(ceo);

    std::cout << "  申请 800 元：\n";
    lead->handle("小王", 800);

    std::cout << "  申请 3200 元：\n";
    lead->handle("小李", 3200);

    std::cout << "  申请 15000 元：\n";
    lead->handle("小张", 15000);

    std::cout << "  说明：请求沿链传递，每个节点只关心自己权限内的事，链的组成可运行时调整。\n";
}
