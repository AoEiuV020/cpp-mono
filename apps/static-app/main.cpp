#include "common/logger.h"
#include "mathlib/calculator.h"
#include "stringlib/processor.h"
#include <iostream>
#include <iomanip>

void printSeparator() {
    std::cout << "\n" << std::string(60, '=') << "\n\n";
}

int main() {
    std::cout << "C++ Mono - 静态链接版本\n";
    std::cout << "演示三个库的功能\n";
    printSeparator();
    
    // 创建计算器和字符串处理器
    mathlib::Calculator calc;
    stringlib::StringProcessor strProc;
    
    // 数学运算测试
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    std::cout << "数学运算测试\n";
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n";
    
    int addResult = calc.add(10, 20);
    int mulResult = calc.multiply(5, 7);
    int factResult = calc.factorial(5);
    int maxResult = calc.maxOfThree(15, 8, 23);
    
    // 字符串处理测试
    std::cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    std::cout << "字符串处理测试\n";
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n";
    
    std::string revResult = strProc.reverse("Hello World");
    std::string joinResult = strProc.join({"C++", "Mono", "Project"}, " - ");
    std::string upperResult = strProc.toUpper("cpp language");
    int wordCount = strProc.countWords("This is a test string");
    
    // 输出结果摘要
    printSeparator();
    std::cout << "结果摘要\n";
    std::cout << std::string(60, '-') << "\n\n";
    
    std::cout << "数学运算结果:\n";
    std::cout << "  10 + 20 = " << addResult << "\n";
    std::cout << "  5 × 7 = " << mulResult << "\n";
    std::cout << "  5! = " << factResult << "\n";
    std::cout << "  Max(15, 8, 23) = " << maxResult << "\n\n";
    
    std::cout << "字符串处理结果:\n";
    std::cout << "  反转 \"Hello World\" = \"" << revResult << "\"\n";
    std::cout << "  连接 [\"C++\", \"Mono\", \"Project\"] = \"" << joinResult << "\"\n";
    std::cout << "  转大写 \"cpp language\" = \"" << upperResult << "\"\n";
    std::cout << "  单词数 \"This is a test string\" = " << wordCount << "\n";
    
    printSeparator();
    std::cout << "测试完成！\n";
    
    return 0;
}
