#include "common/c_api.h"
#include "mathlib/c_api.h"
#include "stringlib/c_api.h"
#include <iostream>
#include <iomanip>
#include <string>

void printSeparator() {
    std::cout << "\n" << std::string(60, '=') << "\n\n";
}

int main() {
    std::cout << "C++ Mono - 动态链接版本\n";
    std::cout << "演示三个库的功能（通过C API）\n";
    printSeparator();
    
    // 创建计算器和字符串处理器（通过C API）
    void* calc = mathlib_calculator_new();
    void* strProc = stringlib_processor_new();
    
    // 数学运算测试
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    std::cout << "数学运算测试\n";
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n";
    
    int addResult = mathlib_calculator_add(calc, 10, 20);
    int mulResult = mathlib_calculator_multiply(calc, 5, 7);
    int factResult = mathlib_calculator_factorial(calc, 5);
    int maxResult = mathlib_calculator_max_of_three(calc, 15, 8, 23);
    
    // 字符串处理测试
    std::cout << "\n━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n";
    std::cout << "字符串处理测试\n";
    std::cout << "━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n";
    
    char* revResult = stringlib_processor_reverse(strProc, "Hello World");
    
    const char* strs[] = {"C++", "Mono", "Project"};
    char* joinResult = stringlib_processor_join(strProc, strs, 3, " - ");
    
    char* upperResult = stringlib_processor_to_upper(strProc, "cpp language");
    int wordCount = stringlib_processor_count_words(strProc, "This is a test string");
    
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
    
    // 清理资源
    stringlib_free_string(revResult);
    stringlib_free_string(joinResult);
    stringlib_free_string(upperResult);
    
    stringlib_processor_delete(strProc);
    mathlib_calculator_delete(calc);
    
    printSeparator();
    std::cout << "测试完成！\n";
    
    return 0;
}
