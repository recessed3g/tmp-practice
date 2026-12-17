#include <iostream>
#include <limits>
#include <string>

bool safeAdd(long long a, long long b, long long& result) {
    if (b > 0 && a > std::numeric_limits<long long>::max() - b) {
        return false;
    }

    if (b < 0 && a < std::numeric_limits<long long>::min() - b) {
        return false;
    }

    result = a + b;
    return true;
}

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

bool containsOnlyDigits(const std::string& text) {
    if (text.empty()) {
        return false;
    }

    for (char symbol : text) {
        if (!isDigit(symbol)) {
            return false;
        }
    }

    return true;
}

int main() {
    std::cout << std::boolalpha;

    std::cout << containsOnlyDigits("123") << '\n';
    std::cout << containsOnlyDigits("12a") << '\n';
    std::cout << containsOnlyDigits("") << '\n';

    long long result = 0;

    if (safeAdd(10, 20, result)) {
        std::cout << "10 + 20 = " << result << '\n';
    } else {
        std::cout << "overflow\n";
    }

    if (safeAdd(std::numeric_limits<long long>::max(), 1, result)) {
        std::cout << "max + 1 = " << result << '\n';
    } else {
        std::cout << "overflow detected\n";
    }

    if (safeAdd(std::numeric_limits<long long>::min(), -1, result)) {
        std::cout << "min - 1 = " << result << '\n';
    } else {
        std::cout << "underflow detected\n";
    }

    return 0;
}