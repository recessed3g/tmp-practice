#include "Statistics.h"
#include <limits>

int stats_sum(const int* data, int size) {
    if (!data || size <= 0) return 0;
    long long sum = 0;
    for (int i = 0; i < size; ++i) sum += data[i];
    if (sum > std::numeric_limits<int>::max()) return std::numeric_limits<int>::max();
    if (sum < std::numeric_limits<int>::min()) return std::numeric_limits<int>::min();
    return static_cast<int>(sum);
}

double stats_average(const int* data, int size) {
    if (!data || size <= 0) return 0.0;
    long long sum = 0;
    for (int i = 0; i < size; ++i) sum += data[i];
    return static_cast<double>(sum) / size;
}

int stats_count_positive(const int* data, int size) {
    if (!data || size <= 0) return 0;
    int count = 0;
    for (int i = 0; i < size; ++i) if (data[i] > 0) ++count;
    return count;
}

int stats_count_negative(const int* data, int size) {
    if (!data || size <= 0) return 0;
    int count = 0;
    for (int i = 0; i < size; ++i) if (data[i] < 0) ++count;
    return count;
}

const char* stats_version() {
    return "Statistics DLL version 1.0";
}
