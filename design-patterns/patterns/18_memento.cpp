/*!
 * \file 18_memento.cpp
 * \brief 备忘录模式：文本编辑器撤销（快照由编辑器创建，历史由看护者保存，外部无法改快照内容）
 */

#include "demos.h"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace
{

// 备忘录：只保存状态，对外只读
class Memento
{
public:
    std::string state() const { return state_; }

private:
    friend class Editor; // 只有 Editor 能创建/读取原始状态
    explicit Memento(std::string state) : state_(std::move(state)) {}
    std::string state_;
};

class Editor
{
public:
    void type(const std::string &text)
    {
        std::cout << "  输入：" << text << "\n";
        text_ += text;
        printCurrent();
    }

    Memento save() const { return Memento(text_); }

    void restore(const Memento &memento)
    {
        text_ = memento.state();
        std::cout << "  撤销后内容：\"" << text_ << "\"\n";
    }

    void printCurrent() const { std::cout << "    当前内容：\"" << text_ << "\"\n"; }

private:
    std::string text_;
};

// 看护者：管理快照栈，不关心快照内容
class History
{
public:
    void push(const Memento &memento) { snapshots_.push_back(memento); }

    bool canUndo() const { return snapshots_.size() > 1; }

    Memento undo()
    {
        if (snapshots_.size() > 1)
        {
            snapshots_.pop_back();
        }
        return snapshots_.back();
    }

private:
    std::vector<Memento> snapshots_;
};

} // namespace

void demo18_memento()
{
    std::cout << "\n[18] 备忘录模式 Memento —— 文本编辑器撤销\n";

    Editor editor;
    History history;
    history.push(editor.save());

    editor.type("Hello");
    history.push(editor.save());

    editor.type(", world");
    history.push(editor.save());

    editor.type("!!!");
    history.push(editor.save());

    std::cout << "  撤销一次：\n";
    editor.restore(history.undo());

    std::cout << "  再撤销一次：\n";
    editor.restore(history.undo());

    std::cout << "  说明：Editor 负责生成/恢复快照，History 只负责存取，二者职责分离且快照不可被篡改。\n";
}
