#pragma once

#ifdef ARRAYLIB_EXPORTS
#define ARRAYLIB_API __declspec(dllexport)
#else
#define ARRAYLIB_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

ARRAYLIB_API int array_sum(const int* data, int size);
ARRAYLIB_API int array_min(const int* data, int size);
ARRAYLIB_API int array_max(const int* data, int size);
ARRAYLIB_API double array_average(const int* data, int size);
ARRAYLIB_API int count_greater(const int* data, int size, int value);

#ifdef __cplusplus
}
#endif
