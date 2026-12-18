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

#ifdef __cplusplus
}
#endif
