#include "expression_engine.h"
#include <iostream>
#include <sstream>
#include <cmath>
#include <cctype>

// Lexer类实现
Lexer::Lexer(const std::string& input) : input(input), position(0) {}

char Lexer::peek() const {
    if (position < input.length())
        return input[position];
    return '\0';
}

char Lexer::advance() {
    if (position < input.length())
        return input[position++];
    return '\0';
}

void Lexer::skipWhitespace() {
    while (position < input.length() && std::isspace(peek())) {
        advance();
    }
}

std::string Lexer::readNumber() {
    std::string result;
    bool hasDecimalPoint = false;
    
    // 处理正负号
    if (peek() == '+' || peek() == '-') {
        result += advance();
    }
    
    // 读取数字部分
    while (position < input.length()) {
        char c = peek();
        if (std::isdigit(c)) {
            result += advance();
        } else if (c == '.' && !hasDecimalPoint) {
            result += advance();
            hasDecimalPoint = true;
        } else {
            break;
        }
    }
    
    return result;
}

std::string Lexer::readIdentifier() {
    std::string result;
    while (position < input.length() && (std::isalnum(peek()) || peek() == '_')) {
        result += advance();
    }
    return result;
}

Token Lexer::getNextToken() {
    skipWhitespace();
    
    if (position >= input.length()) {
        return Token(TokenType::END, "");
    }
    
    char current = peek();
    
    // 处理数字
    if (std::isdigit(current) || 
        ((current == '+' || current == '-') && 
         (position + 1 < input.length() && (std::isdigit(input[position + 1]) || input[position + 1] == '.')))) {
        return Token(TokenType::NUMBER, readNumber());
    }
    
    // 处理运算符
    if (current == '+' || current == '-' || current == '*' || current == '/' || current == '%' || current == '^') {
        advance();
        return Token(TokenType::OPERATOR, std::string(1, current));
    }
    
    // 处理括号
    if (current == '(') {
        advance();
        return Token(TokenType::LEFT_PAREN, "(");
    }
    
    if (current == ')') {
        advance();
        return Token(TokenType::RIGHT_PAREN, ")");
    }
    
    // 处理等号
    if (current == '=') {
        advance();
        return Token(TokenType::EQUAL, "=");
    }
    
    // 处理标识符（变量或函数）
    if (std::isalpha(current) || current == '_') {
        std::string id = readIdentifier();
        // 判断是否为函数调用，检查后面是否紧跟着左括号
        if (position < input.length() && peek() == '(') {
            return Token(TokenType::FUNCTION, id);
        }
        return Token(TokenType::VARIABLE, id);
    }
    
    // 未识别的字符
    throw ExpressionError("Unrecognized character: " + std::string(1, current));
}

void Lexer::reset() {
    position = 0;
}

// ExpressionEngine类实现
ExpressionEngine::ExpressionEngine() : lexer("") {}

double ExpressionEngine::evaluate(const std::string& expression) {
    // 检查是否为赋值语句
    size_t eqPos = expression.find('=');
    if (eqPos != std::string::npos) {
        // 提取变量名
        std::string varName = expression.substr(0, eqPos);
        // 去除变量名两端的空格
        size_t start = varName.find_first_not_of(" ");
        size_t end = varName.find_last_not_of(" ");
        if (start == std::string::npos || end == std::string::npos) {
            throw ExpressionError("Invalid variable name in assignment");
        }
        varName = varName.substr(start, end - start + 1);
        
        // 验证变量名
        if (!std::isalpha(varName[0]) && varName[0] != '_') {
            throw ExpressionError("Invalid variable name: " + varName);
        }
        for (char c : varName) {
            if (!std::isalnum(c) && c != '_') {
                throw ExpressionError("Invalid variable name: " + varName);
            }
        }
        
        // 计算表达式的值
        std::string exprPart = expression.substr(eqPos + 1);
        // 创建新的引擎实例来计算表达式部分，避免递归调用的问题
        ExpressionEngine tempEngine;
        // 复制当前引擎的变量到临时引擎
        for (const auto& var : variables) {
            tempEngine.setVariable(var.first, var.second);
        }
        double value = tempEngine.infixToPostfix(exprPart).empty() ? 0 : tempEngine.evaluatePostfix(tempEngine.infixToPostfix(exprPart));
        
        // 存储变量
        variables[varName] = value;
        return value;
    }
    
    // 普通表达式求值
    std::vector<Token> postfix = infixToPostfix(expression);
    return evaluatePostfix(postfix);
}

void ExpressionEngine::setVariable(const std::string& name, double value) {
    variables[name] = value;
}

double ExpressionEngine::getVariable(const std::string& name) const {
    auto it = variables.find(name);
    if (it == variables.end()) {
        throw ExpressionError("Undefined variable: " + name);
    }
    return it->second;
}

bool ExpressionEngine::hasVariable(const std::string& name) const {
    return variables.find(name) != variables.end();
}

int ExpressionEngine::getPrecedence(const std::string& op) const {
    if (op == "^") return 4;
    if (op == "*" || op == "/" || op == "%") return 3;
    if (op == "+" || op == "-") return 2;
    return 0;
}

bool ExpressionEngine::isLeftAssociative(const std::string& op) const {
    if (op == "^") return false; // 幂运算是右结合的
    return true;
}

std::vector<Token> ExpressionEngine::infixToPostfix(const std::string& expression) {
    Lexer lexer(expression);
    std::vector<Token> output;
    std::stack<Token> operatorStack;
    
    int parenCount = 0;
    
    while (true) {
        Token token = lexer.getNextToken();
        
        if (token.type == TokenType::END) {
            break;
        }
        
        // 数字或变量直接加入输出
        if (token.type == TokenType::NUMBER || token.type == TokenType::VARIABLE) {
            output.push_back(token);
        }
        // 函数直接入栈
        else if (token.type == TokenType::FUNCTION) {
            operatorStack.push(token);
        }
        // 左括号入栈
        else if (token.type == TokenType::LEFT_PAREN) {
            operatorStack.push(token);
            parenCount++;
        }
        // 右括号处理
        else if (token.type == TokenType::RIGHT_PAREN) {
            parenCount--;
            if (parenCount < 0) {
                throw ExpressionError("Mismatched parentheses: too many closing parentheses");
            }
            
            // 弹出操作符直到遇到左括号
            while (!operatorStack.empty() && operatorStack.top().type != TokenType::LEFT_PAREN) {
                output.push_back(operatorStack.top());
                operatorStack.pop();
            }
            
            // 弹出左括号
            if (!operatorStack.empty() && operatorStack.top().type == TokenType::LEFT_PAREN) {
                operatorStack.pop();
                
                // 如果左括号前有函数，将函数加入输出
                if (!operatorStack.empty() && operatorStack.top().type == TokenType::FUNCTION) {
                    output.push_back(operatorStack.top());
                    operatorStack.pop();
                }
            } else {
                throw ExpressionError("Mismatched parentheses: missing opening parenthesis");
            }
        }
        // 操作符处理
        else if (token.type == TokenType::OPERATOR) {
            while (!operatorStack.empty() && 
                   (operatorStack.top().type == TokenType::OPERATOR || operatorStack.top().type == TokenType::FUNCTION) &&
                   ((isLeftAssociative(token.value) && getPrecedence(token.value) <= getPrecedence(operatorStack.top().value)) ||
                    (!isLeftAssociative(token.value) && getPrecedence(token.value) < getPrecedence(operatorStack.top().value)))) {
                output.push_back(operatorStack.top());
                operatorStack.pop();
            }
            operatorStack.push(token);
        }
    }
    
    // 检查括号是否匹配
    if (parenCount > 0) {
        throw ExpressionError("Mismatched parentheses: too many opening parentheses");
    }
    
    // 将剩余的操作符加入输出
    while (!operatorStack.empty()) {
        if (operatorStack.top().type == TokenType::LEFT_PAREN || operatorStack.top().type == TokenType::RIGHT_PAREN) {
            throw ExpressionError("Mismatched parentheses");
        }
        output.push_back(operatorStack.top());
        operatorStack.pop();
    }
    
    return output;
}

double ExpressionEngine::applyOperator(const std::string& op, double a, double b) const {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") {
        if (b == 0) {
            throw ExpressionError("Division by zero");
        }
        return a / b;
    }
    if (op == "%") {
        if (b == 0) {
            throw ExpressionError("Modulo by zero");
        }
        return std::fmod(a, b);
    }
    if (op == "^") return std::pow(a, b);
    
    throw ExpressionError("Unknown operator: " + op);
}

double ExpressionEngine::applyFunction(const std::string& func, double arg) const {
    if (func == "sin") return std::sin(arg);
    if (func == "cos") return std::cos(arg);
    if (func == "tan") return std::tan(arg);
    if (func == "asin") return std::asin(arg);
    if (func == "acos") return std::acos(arg);
    if (func == "atan") return std::atan(arg);
    if (func == "sqrt") {
        if (arg < 0) {
            throw ExpressionError("Square root of negative number");
        }
        return std::sqrt(arg);
    }
    if (func == "log") {
        if (arg <= 0) {
            throw ExpressionError("Logarithm of non-positive number");
        }
        return std::log(arg);
    }
    if (func == "log10") {
        if (arg <= 0) {
            throw ExpressionError("Logarithm of non-positive number");
        }
        return std::log10(arg);
    }
    if (func == "exp") return std::exp(arg);
    if (func == "abs") return std::abs(arg);
    
    throw ExpressionError("Unknown function: " + func);
}

double ExpressionEngine::evaluatePostfix(const std::vector<Token>& postfix) {
    std::stack<double> operandStack;
    
    // 调试输出：显示后缀表达式的内容
    std::cout << "后缀表达式: ";
    for (const Token& token : postfix) {
        std::cout << token.value << " ";
    }
    std::cout << std::endl;
    
    for (const Token& token : postfix) {
        if (token.type == TokenType::NUMBER) {
            double num = std::stod(token.value);
            operandStack.push(num);
            std::cout << "压入数字: " << num << "，栈大小: " << operandStack.size() << std::endl;
        } else if (token.type == TokenType::VARIABLE) {
            double var = getVariable(token.value);
            operandStack.push(var);
            std::cout << "压入变量: " << token.value << "(" << var << ")，栈大小: " << operandStack.size() << std::endl;
        } else if (token.type == TokenType::OPERATOR) {
            if (operandStack.size() < 2) {
                throw ExpressionError("Insufficient operands for operator: " + token.value);
            }
            double b = operandStack.top(); operandStack.pop();
            double a = operandStack.top(); operandStack.pop();
            double result = applyOperator(token.value, a, b);
            operandStack.push(result);
            std::cout << "应用操作符: " << token.value << " " << a << " " << b << " = " << result << "，栈大小: " << operandStack.size() << std::endl;
        } else if (token.type == TokenType::FUNCTION) {
            if (operandStack.empty()) {
                throw ExpressionError("Insufficient arguments for function: " + token.value);
            }
            double arg = operandStack.top(); operandStack.pop();
            double result = applyFunction(token.value, arg);
            operandStack.push(result);
            std::cout << "应用函数: " << token.value << "(" << arg << ") = " << result << "，栈大小: " << operandStack.size() << std::endl;
        }
    }
    
    std::cout << "最终栈大小: " << operandStack.size() << std::endl;
    if (operandStack.size() != 1) {
        throw ExpressionError("Invalid expression: too many operands");
    }
    
    return operandStack.top();
}