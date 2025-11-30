#ifndef EXPRESSION_ENGINE_H
#define EXPRESSION_ENGINE_H

#include <string>
#include <vector>
#include <map>
#include <stack>
#include <memory>
#include <stdexcept>

// 记号类型枚举
enum class TokenType {
    NUMBER,
    OPERATOR,
    FUNCTION,
    VARIABLE,
    LEFT_PAREN,
    RIGHT_PAREN,
    EQUAL,
    END
};

// 记号类
class Token {
public:
    TokenType type;
    std::string value;
    Token(TokenType type, const std::string& value) : type(type), value(value) {}
};

// 词法分析器类
class Lexer {
public:
    Lexer(const std::string& input);
    Token getNextToken();
    void reset();

private:
    std::string input;
    size_t position;
    char peek() const;
    char advance();
    void skipWhitespace();
    std::string readNumber();
    std::string readIdentifier();
};

// 表达式引擎类
class ExpressionEngine {
public:
    ExpressionEngine();
    double evaluate(const std::string& expression);
    void setVariable(const std::string& name, double value);
    double getVariable(const std::string& name) const;
    bool hasVariable(const std::string& name) const;

private:
    Lexer lexer;
    std::map<std::string, double> variables;
    std::vector<Token> infixToPostfix(const std::string& expression);
    int getPrecedence(const std::string& op) const;
    bool isLeftAssociative(const std::string& op) const;
    double applyOperator(const std::string& op, double a, double b) const;
    double applyFunction(const std::string& func, double arg) const;
    double evaluatePostfix(const std::vector<Token>& postfix);
};

// 自定义异常类
class ExpressionError : public std::runtime_error {
public:
    ExpressionError(const std::string& message) : std::runtime_error(message) {}
};

#endif // EXPRESSION_ENGINE_H