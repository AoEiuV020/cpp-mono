#include "calculator.h"
#include "../common/utils.h"
#include <sstream>

namespace mathlib {

Calculator::Calculator() {
    logger = std::make_unique<common::Logger>("MathLib");
}

int Calculator::add(int a, int b) {
    std::ostringstream oss;
    oss << "执行加法: " << a << " + " << b;
    logger->log(oss.str());
    
    int result = a + b;
    
    oss.str("");
    oss << "加法结果: " << result;
    logger->log(oss.str());
    
    return result;
}

int Calculator::multiply(int a, int b) {
    std::ostringstream oss;
    oss << "执行乘法: " << a << " × " << b;
    logger->log(oss.str());
    
    int result = a * b;
    
    oss.str("");
    oss << "乘法结果: " << result;
    logger->log(oss.str());
    
    return result;
}

int Calculator::factorial(int n) {
    std::ostringstream oss;
    oss << "计算阶乘: " << n << "!";
    logger->log(oss.str());
    
    if (n < 0) {
        logger->log("错误: 负数没有阶乘");
        return 0;
    }
    
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    
    oss.str("");
    oss << "阶乘结果: " << n << "! = " << result;
    logger->log(oss.str());
    
    return result;
}

int Calculator::maxOfThree(int a, int b, int c) {
    std::ostringstream oss;
    oss << "求三个数的最大值: " << a << ", " << b << ", " << c;
    logger->log(oss.str());
    
    int result = common::max(common::max(a, b), c);
    
    oss.str("");
    oss << "最大值: " << result;
    logger->log(oss.str());
    
    return result;
}

} // namespace mathlib
