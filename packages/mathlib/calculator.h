#ifndef MATHLIB_CALCULATOR_H
#define MATHLIB_CALCULATOR_H

#include "../common/logger.h"
#include <memory>

namespace mathlib {

class Calculator {
private:
    std::unique_ptr<common::Logger> logger;

public:
    Calculator();
    
    int add(int a, int b);
    int multiply(int a, int b);
    int factorial(int n);
    int maxOfThree(int a, int b, int c);
};

} // namespace mathlib

#endif // MATHLIB_CALCULATOR_H
