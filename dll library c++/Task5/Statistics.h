#pragma once

#ifdef STATISTICS_EXPORTS
#define STATISTICS_API __declspec(dllexport)
#else
#define STATISTICS_API __declspec(dllimport)
#endif

#ifdef __cplusplus
extern "C" {
#endif

STATISTICS_API int stats_sum(const int* data, int size);
STATISTICS_API double stats_average(const int* data, int size);
STATISTICS_API int stats_count_positive(const int* data, int size);
STATISTICS_API int stats_count_negative(const int* data, int size);
STATISTICS_API const char* stats_version();

#ifdef __cplusplus
}
#endif
