#include "ArrayLib.h"
#include <limits>

int array_sum(const int* data, int size) {
    if (!data || size <= 0) return 0;
    long long sum = 0;
    for (int i = 0; i < size; ++i) sum += data[i];
    if (sum > std::numeric_limits<int>::max()) return std::numeric_limits<int>::max();
    if (sum < std::numeric_limits<int>::min()) return std::numeric_limits<int>::min();
    return static_cast<int>(sum);
}

int array_min(const int* data, int size) {
    if (!data || size <= 0) return 0;
    int result = data[0];
    for (int i = 1; i < size; ++i) if (data[i] < result) result = data[i];
    return result;
}

int array_max(const int* data, int size) {
    if (!data || size <= 0) return 0;
    int result = data[0];
    for (int i = 1; i < size; ++i) if (data[i] > result) result = data[i];
    return result;
}

double array_average(const int* data, int size) {
    if (!data || size <= 0) return 0.0;
    long long sum = 0;
    for (int i = 0; i < size; ++i) sum += data[i];
    return static_cast<double>(sum) / size;
}

int count_greater(const int* data, int size, int value) {
    if (!data || size <= 0) return 0;
    int count = 0;
    for (int i = 0; i < size; ++i) if (data[i] > value) ++count;
    return count;
}
