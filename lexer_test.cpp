#include "expression_engine.h"
#include <iostream>

// 测试词法分析器的程序
int main() {
    try {
        std::string expression = "4+5*2";
        std::cout << "分析表达式: " << expression << std::endl;
        
        Lexer lexer(expression);
        
        // 逐个获取标记并显示
        std::cout << "词法分析结果:" << std::endl;
        while (true) {
            Token token = lexer.getNextToken();
            
            std::cout << "标记类型: ";
            switch (token.type) {
                case TokenType::NUMBER: std::cout << "NUMBER";
                    break;
                case TokenType::OPERATOR: std::cout << "OPERATOR";
                    break;
                case TokenType::FUNCTION: std::cout << "FUNCTION";
                    break;
                case TokenType::VARIABLE: std::cout << "VARIABLE";
                    break;
                case TokenType::LEFT_PAREN: std::cout << "LEFT_PAREN";
                    break;
                case TokenType::RIGHT_PAREN: std::cout << "RIGHT_PAREN";
                    break;
                case TokenType::EQUAL: std::cout << "EQUAL";
                    break;
                case TokenType::END: std::cout << "END";
                    break;
                default: std::cout << "UNKNOWN";
            }
            std::cout << ", 值: '" << token.value << "'" << std::endl;
            
            if (token.type == TokenType::END) {
                break;
            }
        }
        
    } catch (const ExpressionError& e) {
        std::cerr << "错误: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "异常: " << e.what() << std::endl;
    }
    
    return 0;
}