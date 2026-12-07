/*!
 * \file 13_adapter.cpp
 * \brief 适配器模式：把老式打印机接口适配成新的文档打印接口（对象适配器）
 */

#include "demos.h"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <utility>

namespace
{

// 新系统期望的接口
class DocumentPrinter
{
public:
    virtual ~DocumentPrinter() = default;
    virtual void print(const std::string &title, const std::string &body) const = 0;
    virtual std::string name() const = 0;
};

// 第三方/遗留组件：接口不一样（单参数、只认大写标题、没有标题概念）
class LegacyPrinter
{
public:
    void printLegacy(const std::string &text) const
    {
        std::cout << "    [老打印机] " << text << "\n";
    }
};

// 对象适配器：持有遗留组件，把新接口翻译成旧接口
class LegacyPrinterAdapter : public DocumentPrinter
{
public:
    LegacyPrinterAdapter() : legacy_(std::make_unique<LegacyPrinter>()) {}

    void print(const std::string &title, const std::string &body) const override
    {
        std::string header = title;
        std::transform(header.begin(), header.end(), header.begin(),
                       [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        legacy_->printLegacy("== " + header + " ==");
        legacy_->printLegacy(body);
    }

    std::string name() const override { return "老打印机的适配器"; }

private:
    std::unique_ptr<LegacyPrinter> legacy_;
};

} // namespace

void demo13_adapter()
{
    std::cout << "\n[13] 适配器模式 Adapter —— 老打印机接入新文档系统\n";

    std::unique_ptr<DocumentPrinter> printer = std::make_unique<LegacyPrinterAdapter>();
    std::cout << "  使用 " << printer->name() << "：\n";
    printer->print("Quarterly Report", "销量同比增长 12%");

    std::cout << "  说明：调用方只认识 DocumentPrinter；适配器负责参数翻译（补标题、转大写、拼装）。\n";
}
