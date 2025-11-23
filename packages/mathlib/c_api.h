#ifndef MATHLIB_C_API_H
#define MATHLIB_C_API_H

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
    #ifdef MATHLIB_EXPORTS
        #define MATHLIB_API __declspec(dllexport)
    #else
        #define MATHLIB_API __declspec(dllimport)
    #endif
#else
    #define MATHLIB_API __attribute__((visibility("default")))
#endif

// Calculator C API
MATHLIB_API void* mathlib_calculator_new();
MATHLIB_API void mathlib_calculator_delete(void* calc);
MATHLIB_API int mathlib_calculator_add(void* calc, int a, int b);
MATHLIB_API int mathlib_calculator_multiply(void* calc, int a, int b);
MATHLIB_API int mathlib_calculator_factorial(void* calc, int n);
MATHLIB_API int mathlib_calculator_max_of_three(void* calc, int a, int b, int c);

#ifdef __cplusplus
}
#endif

#endif // MATHLIB_C_API_H
