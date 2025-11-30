#include "expression_engine.h"
#include <iostream>
#include <string>

void printHelp() {
    std::cout << "数学表达式求值引擎 v1.0" << std::endl;
    std::cout << "支持的功能：" << std::endl;
    std::cout << "  - 基本算术运算：+, -, *, /, %, ^ (加减乘除、取模、幂运算)" << std::endl;
    std::cout << "  - 数学函数：sin, cos, tan, asin, acos, atan, sqrt, log, log10, exp, abs" << std::endl;
    std::cout << "  - 变量赋值：x = 10" << std::endl;
    std::cout << "  - 括号嵌套表达式" << std::endl;
    std::cout << "命令：" << std::endl;
    std::cout << "  help - 显示此帮助信息" << std::endl;
    std::cout << "  vars - 列出所有已定义的变量" << std::endl;
    std::cout << "  clear - 清除所有变量" << std::endl;
    std::cout << "  exit - 退出程序" << std::endl;
}

int main() {
    ExpressionEngine engine;
    std::string input;
    
    printHelp();
    std::cout << "\n请输入表达式 (输入 'exit' 退出):" << std::endl;
    
    while (true) {
        std::cout << "> ";
        std::getline(std::cin, input);
        
        // 处理命令
        if (input == "exit" || input == "quit") {
            break;
        } else if (input == "help") {
            printHelp();
            continue;
        } else if (input == "vars") {
            // 这里简化处理，实际上ExpressionEngine类需要提供一个方法来列出所有变量
            std::cout << "变量列表功能尚未完全实现，请使用直接引用的方式验证变量" << std::endl;
            continue;
        } else if (input == "clear") {
            // 重置引擎以清除所有变量
            engine = ExpressionEngine();
            std::cout << "所有变量已清除" << std::endl;
            continue;
        } else if (input.empty()) {
            continue;
        }
        
        try {
            // 尝试计算表达式
            double result = engine.evaluate(input);
            std::cout << "结果: " << result << std::endl;
        } catch (const ExpressionError& e) {
            std::cerr << "错误: " << e.what() << std::endl;
        } catch (const std::exception& e) {
            std::cerr << "异常: " << e.what() << std::endl;
        }
    }
    
    std::cout << "感谢使用表达式求值引擎！" << std::endl;
    return 0;
}