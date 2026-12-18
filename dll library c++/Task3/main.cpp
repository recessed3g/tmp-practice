#include <iostream>
#include <vector>
#include "ArrayLib.h"

int main() {
    int n;
    std::cout << "Array size: ";
    if (!(std::cin >> n) || n <= 0) {
        std::cerr << "Invalid array size\n";
        return 1;
    }

    std::vector<int> values(n);
    std::cout << "Enter " << n << " integers: ";
    for (int& value : values) {
        if (!(std::cin >> value)) {
            std::cerr << "Invalid array data\n";
            return 1;
        }
    }

    std::cout << "Sum: " << array_sum(values.data(), n) << '\n'
              << "Min: " << array_min(values.data(), n) << '\n'
              << "Max: " << array_max(values.data(), n) << '\n'
              << "Average: " << array_average(values.data(), n) << '\n';

    int threshold;
    std::cout << "Count greater than: ";
    if (!(std::cin >> threshold)) return 1;
    std::cout << "Count: " << count_greater(values.data(), n, threshold) << '\n';
    return 0;
}
