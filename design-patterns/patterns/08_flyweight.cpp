/*!
 * \file 08_flyweight.cpp
 * \brief 享元模式：文本排版（字符字形共享，位置信息外部化）
 */

#include "demos.h"

#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

namespace
{

// 享元：内部状态（字符、字体、字号），同类字符全局只有一份
class Glyph
{
public:
    Glyph(char ch, std::string font, int size) : ch_(ch), font_(std::move(font)), size_(size) {}

    // 外部状态（行、列）通过参数传入，不保存在享元里
    void draw(int row, int col) const
    {
        std::cout << "    '" << ch_ << "' @" << font_ << size_ << " pt -> (" << row << "," << col << ")\n";
    }

private:
    char ch_;
    std::string font_;
    int size_;
};

// 享元工厂：按 (字符, 字体, 字号) 复用对象
class GlyphFactory
{
public:
    std::shared_ptr<Glyph> get(char ch, const std::string &font, int size)
    {
        const auto key = std::make_tuple(ch, font, size);
        const auto it = pool_.find(key);
        if (it != pool_.end())
        {
            ++hits_;
            return it->second;
        }
        auto glyph = std::make_shared<Glyph>(ch, font, size);
        pool_.emplace(key, glyph);
        ++created_;
        return glyph;
    }

    void report() const
    {
        std::cout << "  字形对象：实际创建 " << created_ << " 个，复用命中 " << hits_ << " 次\n";
    }

private:
    std::map<std::tuple<char, std::string, int>, std::shared_ptr<Glyph>> pool_;
    int created_ = 0;
    int hits_ = 0;
};

// 外部状态：一个字符出现在哪一行哪一列
struct PlacedChar
{
    std::shared_ptr<Glyph> glyph;
    int row;
    int col;
};

} // namespace

void demo08_flyweight()
{
    std::cout << "\n[08] 享元模式 Flyweight —— 文档中重复字符只保存一份字形\n";

    GlyphFactory factory;
    std::vector<PlacedChar> page;

    // 模拟排版："ABABAB" 每个字符都带自己的坐标，但字形对象只有 2 个
    const std::string text = "ABABAB";
    for (std::size_t i = 0; i < text.size(); ++i)
    {
        page.push_back(PlacedChar{factory.get(text[i], "思源宋体", 12), 0, static_cast<int>(i)});
    }
    // 标题行用另一组字体/字号
    page.push_back(PlacedChar{factory.get('A', "苹方", 24), 1, 0});

    for (const PlacedChar &item : page)
    {
        item.glyph->draw(item.row, item.col);
    }

    factory.report();
    std::cout << "  说明：共 " << page.size() << " 个字符位置，却只创建了少量 Glyph；坐标是外部状态。\n";
}
