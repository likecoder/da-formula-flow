#include <iostream>
#include <string>
#include <vector>
#include <stack>
#include <map>
#include <cmath>
#include <stdexcept>
#include <sstream>
#include <cctype>

using namespace std;

// 记号类型枚举
enum TokenType {
    NUMBER,       // 数值
    OPERATOR,     // 运算符
    FUNCTION,     // 函数
    VARIABLE,     // 变量
    LPAREN,       // 左括号
    RPAREN,       // 右括号
    ASSIGNMENT    // 赋值运算符 (=)
};

// 记号结构体
struct Token {
    TokenType type;
    string value;
    Token(TokenType t, const string& v) : type(t), value(v) {}
};

// 运算符优先级和结合性
struct OperatorInfo {
    int precedence;  // 优先级，值越高优先级越高
    bool leftAssoc;  // 左结合性 (true) 或右结合性 (false)
    // 默认构造函数
    OperatorInfo() : precedence(0), leftAssoc(true) {}
    // 带参数的构造函数
    OperatorInfo(int p, bool la) : precedence(p), leftAssoc(la) {}
};

// 全局运算符信息映射
map<string, OperatorInfo> operatorInfoMap = {
    {"+", OperatorInfo(1, true)},
    {"-", OperatorInfo(1, true)},
    {"*", OperatorInfo(2, true)},
    {"/", OperatorInfo(2, true)},
    {"%", OperatorInfo(2, true)},
    {"^", OperatorInfo(3, false)}  // 幂运算右结合
};

// 全局函数映射
map<string, double (*)(double)> functionMap = {
    {"sin", sin},
    {"cos", cos},
    {"tan", tan},
    {"sqrt", sqrt},
    {"log", log},
    {"log10", log10},
    {"exp", exp},
    {"abs", fabs}
};

// 全局变量表
map<string, double> variableMap;

// 词法分析器：将输入字符串转换为记号序列
vector<Token> tokenize(const string& input) {
    vector<Token> tokens;
    stringstream ss(input);
    char c;
    
    while (ss.get(c)) {
        // 跳过空格
        if (isspace(c)) {
            continue;
        }
        
        // 处理数字和小数点
        if (isdigit(c) || c == '.') {
            string numStr;
            numStr += c;
            
            // 继续读取数字和小数点
            while (ss.get(c)) {
                if (isdigit(c) || c == '.') {
                    numStr += c;
                } else {
                    ss.unget();  // 放回非数字字符
                    break;
                }
            }
            
            tokens.emplace_back(NUMBER, numStr);
        }
        // 处理运算符和括号
        else if (c == '+' || c == '-' || c == '*' || c == '/' || 
                 c == '%' || c == '^' || c == '(' || c == ')') {
            string opStr(1, c);
            if (c == '(') {
                tokens.emplace_back(LPAREN, opStr);
            } else if (c == ')') {
                tokens.emplace_back(RPAREN, opStr);
            } else {
                tokens.emplace_back(OPERATOR, opStr);
            }
        }
        // 处理赋值运算符
        else if (c == '=') {
            tokens.emplace_back(ASSIGNMENT, "=");
        }
        // 处理标识符（函数名或变量名）
        else if (isalpha(c) || c == '_') {
            string idStr;
            idStr += c;
            
            // 继续读取字母、数字或下划线
            while (ss.get(c)) {
                if (isalnum(c) || c == '_') {
                    idStr += c;
                } else {
                    ss.unget();  // 放回非标识符字符
                    break;
                }
            }
            
            // 检查是否为函数名
            if (functionMap.find(idStr) != functionMap.end()) {
                tokens.emplace_back(FUNCTION, idStr);
            } else {
                tokens.emplace_back(VARIABLE, idStr);
            }
        }
        // 非法字符
        else {
            throw invalid_argument("Invalid character: " + string(1, c));
        }
    }
    
    return tokens;
}

// 调度场算法：将中缀表达式转换为后缀表达式
vector<Token> infixToPostfix(const vector<Token>& infixTokens) {
    vector<Token> postfixTokens;
    stack<Token> operatorStack;
    
    for (const Token& token : infixTokens) {
        switch (token.type) {
            case NUMBER:
            case VARIABLE:
                postfixTokens.push_back(token);
                break;
                
            case FUNCTION:
                operatorStack.push(token);
                break;
                
            case LPAREN:
                operatorStack.push(token);
                break;
                
            case RPAREN:
                // 弹出运算符直到遇到左括号
                while (!operatorStack.empty() && operatorStack.top().type != LPAREN) {
                    postfixTokens.push_back(operatorStack.top());
                    operatorStack.pop();
                }
                
                if (operatorStack.empty()) {
                    throw invalid_argument("Mismatched parentheses: missing '('");
                }
                
                operatorStack.pop();  // 弹出左括号
                
                // 如果左括号上面是函数，将函数弹出到输出
                if (!operatorStack.empty() && operatorStack.top().type == FUNCTION) {
                    postfixTokens.push_back(operatorStack.top());
                    operatorStack.pop();
                }
                break;
                
            case OPERATOR:
                while (!operatorStack.empty() && operatorStack.top().type == OPERATOR) {
                    const OperatorInfo& currentOpInfo = operatorInfoMap[token.value];
                    const OperatorInfo& stackOpInfo = operatorInfoMap[operatorStack.top().value];
                    
                    // 比较优先级和结合性
                    if ((currentOpInfo.leftAssoc && currentOpInfo.precedence <= stackOpInfo.precedence) ||
                        (!currentOpInfo.leftAssoc && currentOpInfo.precedence < stackOpInfo.precedence)) {
                        postfixTokens.push_back(operatorStack.top());
                        operatorStack.pop();
                    } else {
                        break;
                    }
                }
                operatorStack.push(token);
                break;
                
            default:
                throw invalid_argument("Invalid token type");
        }
    }
    
    // 弹出栈中剩余的所有运算符
    while (!operatorStack.empty()) {
        if (operatorStack.top().type == LPAREN || operatorStack.top().type == RPAREN) {
            throw invalid_argument("Mismatched parentheses: missing ')'");
        }
        postfixTokens.push_back(operatorStack.top());
        operatorStack.pop();
    }
    
    return postfixTokens;
}

// 计算后缀表达式的值
double evaluatePostfix(const vector<Token>& postfixTokens) {
    stack<double> valueStack;
    
    for (const Token& token : postfixTokens) {
        switch (token.type) {
            case NUMBER:
                valueStack.push(stod(token.value));
                break;
                
            case VARIABLE:
                if (variableMap.find(token.value) == variableMap.end()) {
                    throw invalid_argument("Undefined variable: " + token.value);
                }
                valueStack.push(variableMap[token.value]);
                break;
                
            case OPERATOR:
                {
                if (valueStack.size() < 2) {
                    throw invalid_argument("Operator missing operands");
                }
                
                double b = valueStack.top();
                valueStack.pop();
                double a = valueStack.top();
                valueStack.pop();
                double result;
                
                if (token.value == "+") {
                    result = a + b;
                } else if (token.value == "-") {
                    result = a - b;
                } else if (token.value == "*") {
                    result = a * b;
                } else if (token.value == "/") {
                    if (b == 0) {
                        throw invalid_argument("Division by zero error");
                    }
                    result = a / b;
                } else if (token.value == "%") {
                    if (b == 0) {
                        throw invalid_argument("Division by zero error");
                    }
                    result = fmod(a, b);
                } else if (token.value == "^") {
                    result = pow(a, b);
                } else {
                    throw invalid_argument("Invalid operator: " + token.value);
                }
                
                valueStack.push(result);
                }
                break;
                
            case FUNCTION:
                {
                if (valueStack.empty()) {
                    throw invalid_argument("Function missing argument");
                }
                
                double arg = valueStack.top();
                valueStack.pop();
                double funcResult = functionMap[token.value](arg);
                valueStack.push(funcResult);
                }
                break;
                
            default:
                throw invalid_argument("Invalid token type");
        }
    }
    
    if (valueStack.size() != 1) {
        throw invalid_argument("Invalid expression: operands and operators do not match");
    }
    
    return valueStack.top();
}

// 处理赋值语句：例如 "x = 10"
void handleAssignment(const string& input) {
    size_t assignPos = input.find('=');
    if (assignPos == string::npos) {
        throw invalid_argument("Assignment statement format error: missing '='");
    }
    
    // 提取变量名
    string varPart = input.substr(0, assignPos);
    stringstream varSS(varPart);
    string varName;
    varSS >> varName;
    
    // 检查变量名是否有效
    if (varName.empty() || !isalpha(varName[0]) && varName[0] != '_') {
        throw invalid_argument("Invalid variable name");
    }
    for (char c : varName) {
        if (!isalnum(c) && c != '_') {
            throw invalid_argument("Invalid variable name");
        }
    }
    
    // 提取并计算表达式部分
    string exprPart = input.substr(assignPos + 1);
    if (exprPart.empty()) {
        throw invalid_argument("Assignment statement format error: missing expression");
    }
    
    try {
        vector<Token> infixTokens = tokenize(exprPart);
        vector<Token> postfixTokens = infixToPostfix(infixTokens);
        double value = evaluatePostfix(postfixTokens);
        
        variableMap[varName] = value;
        cout << varName << " = " << value << endl;
    } catch (const exception& e) {
        throw invalid_argument("Assignment statement error: " + string(e.what()));
    }
}

// 主函数：读取用户输入并处理
int main() {
    cout << "Mathematical Expression Evaluator" << endl;
    cout << "Supports: floating-point numbers, operators(+,-,*,/,%,^), functions(sin,cos,tan,sqrt,log,log10,exp,abs), variable assignment" << endl;
    cout << "Enter 'quit' or 'exit' to quit the program" << endl;
    cout << "Input examples:" << endl;
    cout << "  3 + 4 * 2" << endl;
    cout << "  sin(3.14159/2)" << endl;
    cout << "  x = 10" << endl;
    cout << "  x * 2 + sqrt(16)" << endl;
    cout << endl;
    
    string input;
    while (true) {
        cout << "> ";
        getline(cin, input);
        
        if (input.empty()) {
            continue;
        }
        
        // 检查是否退出程序
        if (input == "quit" || input == "exit") {
            break;
        }
        
        try {
            // 检查是否为赋值语句
            if (input.find('=') != string::npos) {
                handleAssignment(input);
            } else {
                // 普通表达式求值
                vector<Token> infixTokens = tokenize(input);
                vector<Token> postfixTokens = infixToPostfix(infixTokens);
                double result = evaluatePostfix(postfixTokens);
                cout << "Result: " << result << endl;
            }
        } catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }
        
        cout << endl;
    }
    
    cout << "Program exited" << endl;
    return 0;
}
