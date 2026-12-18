#include <windows.h>
#include <iostream>

using SumFunction = int (*)(const int*, int);
using AverageFunction = double (*)(const int*, int);
using CountFunction = int (*)(const int*, int);
using VersionFunction = const char* (*)();

int main() {
    HMODULE library = LoadLibraryA("Statistics.dll");
    if (!library) {
        std::cerr << "Error: cannot load Statistics.dll\n";
        return 1;
    }

    auto stats_sum = reinterpret_cast<SumFunction>(
        GetProcAddress(library, "stats_sum"));
    auto stats_average = reinterpret_cast<AverageFunction>(
        GetProcAddress(library, "stats_average"));
    auto stats_count_positive = reinterpret_cast<CountFunction>(
        GetProcAddress(library, "stats_count_positive"));
    auto stats_count_negative = reinterpret_cast<CountFunction>(
        GetProcAddress(library, "stats_count_negative"));
    auto stats_version = reinterpret_cast<VersionFunction>(
        GetProcAddress(library, "stats_version"));

    if (!stats_sum || !stats_average || !stats_count_positive ||
        !stats_count_negative || !stats_version) {
        std::cerr << "Error: required function not found\n";
        FreeLibrary(library);
        return 1;
    }

    int values[] = {12, -4, 0, 7, -9, 15, 3, -1, 8, 0};
    constexpr int size = sizeof(values) / sizeof(values[0]);

    std::cout << "Array: ";
    for (int i = 0; i < size; ++i)
        std::cout << values[i] << (i + 1 == size ? '\n' : ' ');

    std::cout << "Sum: " << stats_sum(values, size) << '\n'
              << "Average: " << stats_average(values, size) << '\n'
              << "Positive: " << stats_count_positive(values, size) << '\n'
              << "Negative: " << stats_count_negative(values, size) << '\n'
              << "Version: " << stats_version() << '\n';

    FreeLibrary(library);
    return 0;
}
