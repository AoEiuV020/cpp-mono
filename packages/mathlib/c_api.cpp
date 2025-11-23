#include "c_api.h"
#include "calculator.h"

void* mathlib_calculator_new() {
    return new mathlib::Calculator();
}

void mathlib_calculator_delete(void* calc) {
    delete static_cast<mathlib::Calculator*>(calc);
}

int mathlib_calculator_add(void* calc, int a, int b) {
    return static_cast<mathlib::Calculator*>(calc)->add(a, b);
}

int mathlib_calculator_multiply(void* calc, int a, int b) {
    return static_cast<mathlib::Calculator*>(calc)->multiply(a, b);
}

int mathlib_calculator_factorial(void* calc, int n) {
    return static_cast<mathlib::Calculator*>(calc)->factorial(n);
}

int mathlib_calculator_max_of_three(void* calc, int a, int b, int c) {
    return static_cast<mathlib::Calculator*>(calc)->maxOfThree(a, b, c);
}
