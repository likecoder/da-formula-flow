#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <map>
#include <cmath>
#include <stdexcept>
#include <cctype>
#include <algorithm>

using namespace std;

// 记号类型枚举
enum TokenType {
    NUMBER,       // 数字
    OPERATOR,     // 运算符
    FUNCTION,     // 函数
    L_PAREN,      // 左括号
    R_PAREN,      // 右括号
    COMMA,        // 逗号
    VARIABLE,     // 变量
    ASSIGNMENT    // 赋值运算符
};

// 记号结构体
struct Token {
    TokenType type;
    string value;
    Token(TokenType t, string v) : type(t), value(v) {}
};

// 运算符优先级和结合性
struct OperatorInfo {
    int precedence;
    bool leftAssociative;
    // 默认构造函数
    OperatorInfo() : precedence(0), leftAssociative(true) {}
    // 带参数的构造函数
    OperatorInfo(int p, bool la) : precedence(p), leftAssociative(la) {}
};

// 符号表（变量存储）
map<string, double> symbolTable;

// 运算符信息映射
map<string, OperatorInfo> operatorMap = {
    {"+", OperatorInfo(1, true)},
    {"-", OperatorInfo(1, true)},
    {"*", OperatorInfo(2, true)},
    {"/", OperatorInfo(2, true)},
    {"%", OperatorInfo(2, true)},
    {"^", OperatorInfo(3, false)},
    {"=", OperatorInfo(0, false)} // 赋值运算符是右结合的
};

// 函数列表
map<string, double (*)(double)> functionMap = {
    {"sin", sin},
    {"cos", cos},
    {"tan", tan},
    {"asin", asin},
    {"acos", acos},
    {"atan", atan},
    {"sqrt", sqrt},
    {"log", log},
    {"log10", log10},
    {"exp", exp},
    {"abs", fabs}
};

// 词法分析器：将输入字符串转换为记号列表
vector<Token> tokenize(const string& input) {
    vector<Token> tokens;
    string current;
    int i = 0;
    int n = input.size();

    while (i < n) {
        char c = input[i];

        // 跳过空格
        if (isspace(c)) {
            i++;
            continue;
        }

        // 处理数字（包括小数点）
        if (isdigit(c) || c == '.') {
            current.clear();
            bool hasDot = false;
            while (i < n && (isdigit(input[i]) || (input[i] == '.' && !hasDot))) {
                if (input[i] == '.') hasDot = true;
                current += input[i];
                i++;
            }
            tokens.emplace_back(NUMBER, current);
        }
        // 处理字母和下划线（变量或函数）
        else if (isalpha(c) || c == '_') {
            current.clear();
            while (i < n && (isalnum(input[i]) || input[i] == '_')) {
                current += input[i];
                i++;
            }
            // 检查是否是函数
            if (functionMap.find(current) != functionMap.end()) {
                tokens.emplace_back(FUNCTION, current);
            } else {
                tokens.emplace_back(VARIABLE, current);
            }
        }
        // 处理运算符
        else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '%' || c == '^' || c == '=') {
            current = string(1, c);
            tokens.emplace_back(c == '=' ? ASSIGNMENT : OPERATOR, current);
            i++;
        }
        // 处理括号
        else if (c == '(') {
            tokens.emplace_back(L_PAREN, "(");
            i++;
        } else if (c == ')') {
            tokens.emplace_back(R_PAREN, ")");
            i++;
        }
        // 处理逗号
        else if (c == ',') {
            tokens.emplace_back(COMMA, ",");
            i++;
        }
        // 未知字符
        else {
            throw runtime_error("Unknown character: " + string(1, c));
        }
    }

    return tokens;
}

// 调度场算法：将中缀表达式转换为后缀表达式
vector<Token> infixToPostfix(const vector<Token>& tokens) {
    vector<Token> postfix;
    stack<Token> opStack;

    for (auto it = tokens.begin(); it != tokens.end(); ++it) {
        const Token& token = *it;
        switch (token.type) {
            case NUMBER:
                postfix.push_back(token);
                break;
            case VARIABLE:
                postfix.push_back(token);
                break;
            case FUNCTION:
                opStack.push(token);
                break;
            case COMMA:
                // 弹出直到左括号
                while (!opStack.empty() && opStack.top().type != L_PAREN) {
                    postfix.push_back(opStack.top());
                    opStack.pop();
                }
                if (opStack.empty()) {
                    throw runtime_error("Mismatched parentheses or misplaced comma");
                }
                break;
            case L_PAREN:
                opStack.push(token);
                break;
            case R_PAREN:
                // 弹出直到左括号
                while (!opStack.empty() && opStack.top().type != L_PAREN) {
                    postfix.push_back(opStack.top());
                    opStack.pop();
                }
                if (opStack.empty()) {
                    throw runtime_error("Mismatched parentheses");
                }
                opStack.pop(); // 弹出左括号
                // 如果栈顶是函数，也弹出
                if (!opStack.empty() && opStack.top().type == FUNCTION) {
                    postfix.push_back(opStack.top());
                    opStack.pop();
                }
                break;
            case OPERATOR:
            case ASSIGNMENT:
                while (!opStack.empty() && opStack.top().type != L_PAREN) {
                    if (opStack.top().type == OPERATOR || opStack.top().type == ASSIGNMENT || opStack.top().type == FUNCTION) {
                        int currentPrecedence = operatorMap[token.value].precedence;
                        int topPrecedence = operatorMap[opStack.top().value].precedence;
                        bool currentLeftAssoc = operatorMap[token.value].leftAssociative;

                        if ((currentLeftAssoc && currentPrecedence <= topPrecedence) ||
                            (!currentLeftAssoc && currentPrecedence < topPrecedence)) {
                            postfix.push_back(opStack.top());
                            opStack.pop();
                        } else {
                            break;
                        }
                    } else {
                        break;
                    }
                }
                opStack.push(token);
                break;
        }
    }

    // 弹出剩余的运算符
    while (!opStack.empty()) {
        if (opStack.top().type == L_PAREN || opStack.top().type == R_PAREN) {
            throw runtime_error("Mismatched parentheses");
        }
        postfix.push_back(opStack.top());
        opStack.pop();
    }

    return postfix;
}

// 计算后缀表达式的值
double evaluatePostfix(const vector<Token>& postfix) {
    stack<double> valueStack;
    stack<string> variableStack; // 用于存储变量名，处理赋值

    for (auto it = postfix.begin(); it != postfix.end(); ++it) {
        const Token& token = *it;
        switch (token.type) {
            case NUMBER:
                valueStack.push(stod(token.value));
                break;
            case VARIABLE: {
                // 检查下一个token是否是ASSIGNMENT
                // 如果是，将变量名压入variableStack，否则直接取其值
                bool isAssignmentTarget = false;
                auto nextIt = it + 1;
                if (nextIt != postfix.end() && nextIt->type == ASSIGNMENT) {
                    isAssignmentTarget = true;
                }
                
                if (isAssignmentTarget) {
                    variableStack.push(token.value);
                } else {
                    if (symbolTable.find(token.value) == symbolTable.end()) {
                        throw runtime_error("Undefined variable: " + token.value);
                    }
                    valueStack.push(symbolTable[token.value]);
                }
                break;
            }
            case OPERATOR:
                {
                    if (valueStack.size() < 2) {
                        throw runtime_error("Insufficient operands for operator: " + token.value);
                    }
                    double b = valueStack.top(); valueStack.pop();
                    double a = valueStack.top(); valueStack.pop();
                    double result;

                    if (token.value == "+") result = a + b;
                    else if (token.value == "-") result = a - b;
                    else if (token.value == "*") result = a * b;
                    else if (token.value == "/") {
                        if (b == 0) throw runtime_error("Division by zero");
                        result = a / b;
                    } else if (token.value == "%") {
                        if (b == 0) throw runtime_error("Modulo by zero");
                        result = fmod(a, b);
                    } else if (token.value == "^") result = pow(a, b);
                    else throw runtime_error("Unknown operator: " + token.value);

                    valueStack.push(result);
                }
                break;
            case FUNCTION:
                {
                    if (valueStack.empty()) {
                        throw runtime_error("Insufficient arguments for function: " + token.value);
                    }
                    double arg = valueStack.top(); valueStack.pop();
                    if (functionMap.find(token.value) == functionMap.end()) {
                        throw runtime_error("Unknown function: " + token.value);
                    }
                    valueStack.push(functionMap[token.value](arg));
                }
                break;
            case ASSIGNMENT:
                {
                    if (valueStack.empty() || variableStack.empty()) {
                        throw runtime_error("Insufficient operands for assignment");
                    }
                    double value = valueStack.top(); valueStack.pop();
                    string varName = variableStack.top(); variableStack.pop();
                    symbolTable[varName] = value;
                    valueStack.push(value); // 将赋值结果压回栈，以便后续使用
                }
                break;
        }
    }

    if (valueStack.size() != 1) {
        throw runtime_error("Too many operands");
    }

    return valueStack.top();
}

// 主函数
double evaluateExpression(const string& expression) {
    try {
        vector<Token> tokens = tokenize(expression);
        vector<Token> postfix = infixToPostfix(tokens);
        double result = evaluatePostfix(postfix);
        return result;
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        throw;
    }
}

// 测试预设表达式
void testExpressions() {
    vector<string> testCases = {
        "2 + 3",
        "2 * 3 + 4",
        "(2 + 3) * 4",
        "sqrt(16)",
        "sin(3.1415926535 / 2)",
        "5 / 2",
        "5 % 2",
        "2 ^ 3",
        "x = 10",
        "x + 5"
    };

    cout << "Testing preset expressions..." << endl;
    for (const string& expr : testCases) {
        cout << "> " << expr << endl;
        try {
            double result = evaluateExpression(expr);
            cout << "Result: " << result << endl;
        } catch (const exception&) {
            // 错误已经在evaluateExpression中处理
        }
    }
}

int main() {
    cout << "FormulaFlow - Mathematical Expression Evaluator" << endl;
    cout << "Enter 'quit' to exit." << endl;

    // 测试预设表达式
    testExpressions();

    string input;
    while (true) {
        cout << "> ";
        getline(cin, input);

        // 忽略空行
        if (input.empty()) {
            continue;
        }

        if (input == "quit" || input == "exit") {
            break;
        }

        try {
            double result = evaluateExpression(input);
            cout << "Result: " << result << endl;
        } catch (const exception&) {
            // 错误已经在evaluateExpression中处理
        }
    }

    return 0;
}
