#include "expression_engine.h"
#include <iostream>

// 简单的命令行测试程序
int main() {
    try {
        ExpressionEngine engine;
        
        // 测试简单表达式
        std::string expression = "4+5*2";
        std::cout << "测试表达式: " << expression << std::endl;
        
        // 直接使用evaluate方法
        double result = engine.evaluate(expression);
        std::cout << "结果: " << result << std::endl;
        
    } catch (const ExpressionError& e) {
        std::cerr << "错误: " << e.what() << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "异常: " << e.what() << std::endl;
    }
    
    return 0;
}