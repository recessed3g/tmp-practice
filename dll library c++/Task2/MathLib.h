#pragma once

#ifdef MATHLIB_EXPORTS
#define MATHLIB_API __declspec(dllexport)
#else
#define MATHLIB_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

MATHLIB_API int add(int a, int b);
MATHLIB_API int subtract(int a, int b);
MATHLIB_API int multiply(int a, int b);
MATHLIB_API double divide(double a, double b);
MATHLIB_API int modulo(int a, int b);

#ifdef __cplusplus
}
#endif
