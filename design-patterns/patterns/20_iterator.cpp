/*!
 * \file 20_iterator.cpp
 * \brief 迭代器模式：书架遍历（自定义迭代器，支持 hasNext/next 与范围 for）
 */

#include "demos.h"

#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace
{

struct Book
{
    std::string title;
    std::string author;
};

class BookShelf;

// 迭代器接口
class Iterator
{
public:
    virtual ~Iterator() = default;
    virtual bool hasNext() const = 0;
    virtual const Book &next() = 0;
};

class Aggregate
{
public:
    virtual ~Aggregate() = default;
    virtual std::unique_ptr<Iterator> createIterator() const = 0;
};

class BookShelfIterator : public Iterator
{
public:
    explicit BookShelfIterator(const std::vector<Book> &books) : books_(books) {}

    bool hasNext() const override { return index_ < books_.size(); }

    const Book &next() override { return books_[index_++]; }

private:
    const std::vector<Book> &books_;
    std::size_t index_ = 0;
};

class BookShelf : public Aggregate
{
public:
    void add(Book book) { books_.push_back(std::move(book)); }

    std::unique_ptr<Iterator> createIterator() const override
    {
        return std::make_unique<BookShelfIterator>(books_);
    }

    const std::vector<Book> &books() const { return books_; }

private:
    std::vector<Book> books_;
};

} // namespace

void demo20_iterator()
{
    std::cout << "\n[20] 迭代器模式 Iterator —— 书架遍历\n";

    BookShelf shelf;
    shelf.add(Book{"C++ Primer", "Lippman"});
    shelf.add(Book{"设计模式", "GoF"});
    shelf.add(Book{"算法导论", "CLRS"});

    std::cout << "  使用自定义迭代器：\n";
    std::unique_ptr<Iterator> it = shelf.createIterator();
    int index = 1;
    while (it->hasNext())
    {
        const Book &book = it->next();
        std::cout << "    " << index++ << ". 《" << book.title << "》 - " << book.author << "\n";
    }

    std::cout << "  使用范围 for（同一份数据，另一种遍历方式）：\n";
    for (const Book &book : shelf.books())
    {
        std::cout << "    《" << book.title << "》\n";
    }

    std::cout << "  说明：聚合对象不暴露内部存储，遍历逻辑独立成迭代器，可更换遍历顺序而不改书架。\n";
}
