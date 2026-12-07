/*!
 * \file 07_interpreter.cpp
 * \brief 解释器模式：布尔表达式求值（终结符 + 非终结符 + 递归下降解析）
 */

#include "demos.h"

#include <cctype>
#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace
{

using Context = std::map<std::string, bool>;

// 抽象表达式
class Expression
{
public:
    virtual ~Expression() = default;
    virtual bool evaluate(const Context &context) const = 0;
    virtual std::string text() const = 0;
};

// 终结符：变量
class Variable : public Expression
{
public:
    explicit Variable(std::string name) : name_(std::move(name)) {}
    bool evaluate(const Context &context) const override
    {
        const auto it = context.find(name_);
        return it != context.end() && it->second;
    }
    std::string text() const override { return name_; }

private:
    std::string name_;
};

// 非终结符：与
class AndExpression : public Expression
{
public:
    AndExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {}
    bool evaluate(const Context &context) const override
    {
        return left_->evaluate(context) && right_->evaluate(context);
    }
    std::string text() const override { return "(" + left_->text() + " and " + right_->text() + ")"; }

private:
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;
};

// 非终结符：或
class OrExpression : public Expression
{
public:
    OrExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)
        : left_(std::move(left)), right_(std::move(right)) {}
    bool evaluate(const Context &context) const override
    {
        return left_->evaluate(context) || right_->evaluate(context);
    }
    std::string text() const override { return "(" + left_->text() + " or " + right_->text() + ")"; }

private:
    std::unique_ptr<Expression> left_;
    std::unique_ptr<Expression> right_;
};

// 非终结符：非
class NotExpression : public Expression
{
public:
    explicit NotExpression(std::unique_ptr<Expression> operand) : operand_(std::move(operand)) {}
    bool evaluate(const Context &context) const override { return !operand_->evaluate(context); }
    std::string text() const override { return "(not " + operand_->text() + ")"; }

private:
    std::unique_ptr<Expression> operand_;
};

// 简易词法分析：标识符（含中文）、and、or、not、括号
class Lexer
{
public:
    explicit Lexer(const std::string &source) : source_(source) {}

    std::string next()
    {
        while (pos_ < source_.size() && std::isspace(static_cast<unsigned char>(source_[pos_])) != 0)
        {
            ++pos_;
        }
        if (pos_ >= source_.size())
        {
            return {};
        }
        if (source_[pos_] == '(' || source_[pos_] == ')')
        {
            return std::string(1, source_[pos_++]);
        }
        std::string word;
        while (pos_ < source_.size() && isIdentifierChar(static_cast<unsigned char>(source_[pos_])))
        {
            word += source_[pos_++];
        }
        return word;
    }

private:
    // 中文标识符的每个字节都 >= 0x80，istream 里 isalnum 对它们返回 false，需要单独放行
    static bool isIdentifierChar(unsigned char c)
    {
        return std::isalnum(c) != 0 || c == '_' || c >= 0x80;
    }

    std::string source_;
    std::size_t pos_ = 0;
};

// 递归下降解析：or 优先级最低，其次 and，最后 not
class Parser
{
public:
    explicit Parser(const std::string &source) : lexer_(source) { current_ = lexer_.next(); }

    std::unique_ptr<Expression> parse()
    {
        std::unique_ptr<Expression> expr = parseOr();
        return expr;
    }

private:
    std::unique_ptr<Expression> parseOr()
    {
        std::unique_ptr<Expression> left = parseAnd();
        while (current_ == "or")
        {
            current_ = lexer_.next();
            std::unique_ptr<Expression> right = parseAnd();
            left = std::make_unique<OrExpression>(std::move(left), std::move(right));
        }
        return left;
    }

    std::unique_ptr<Expression> parseAnd()
    {
        std::unique_ptr<Expression> left = parseNot();
        while (current_ == "and")
        {
            current_ = lexer_.next();
            std::unique_ptr<Expression> right = parseNot();
            left = std::make_unique<AndExpression>(std::move(left), std::move(right));
        }
        return left;
    }

    std::unique_ptr<Expression> parseNot()
    {
        if (current_ == "not")
        {
            current_ = lexer_.next();
            return std::make_unique<NotExpression>(parseNot());
        }
        return parsePrimary();
    }

    std::unique_ptr<Expression> parsePrimary()
    {
        if (current_ == "(")
        {
            current_ = lexer_.next();
            std::unique_ptr<Expression> inner = parseOr();
            if (current_ == ")")
            {
                current_ = lexer_.next();
            }
            return inner;
        }
        std::string name = current_;
        current_ = lexer_.next();
        return std::make_unique<Variable>(std::move(name));
    }

    Lexer lexer_;
    std::string current_;
};

void run(const std::string &source, const Context &context)
{
    Parser parser(source);
    std::unique_ptr<Expression> expr = parser.parse();
    std::cout << "  表达式 " << expr->text() << " => " << std::boolalpha << expr->evaluate(context) << "\n";
}

} // namespace

void demo07_interpreter()
{
    std::cout << "\n[07] 解释器模式 Interpreter —— 布尔表达式求值\n";

    Context context{{"登录", true}, {"管理员", false}, {"已验证", true}, {"封禁", false}};
    std::cout << "  变量表：登录=true 管理员=false 已验证=true 封禁=false\n";

    run("登录 and 已验证", context);
    run("管理员 or 已验证", context);
    run("登录 and not 封禁", context);
    run("(管理员 or 已验证) and not 封禁", context);

    std::cout << "  说明：每种语法规则对应一个 Expression 子类，求值即「解释」语法树。\n";
}
