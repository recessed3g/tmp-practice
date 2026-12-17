#include <iostream>
#include <string>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

int maximum(int first, int second) {
    if (first >= second) {
        return first;
    }

    return second;
}

void changeValue(int value) {
    value = 100;
    std::cout << "Inside function: " << value << '\n';
}

void changeValueByReference(int& value) {
    value = 100;
}

void printText(const std::string& text) {
    std::cout << text << '\n';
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

    std::cout << isDigit('0') << ' '
              << isDigit('9') << ' '
              << isDigit('a') << ' '
              << isDigit('-') << ' '
              << isDigit(' ') << '\n';

    std::cout << maximum(3, 7) << '\n';
    std::cout << maximum(7, 3) << '\n';
    std::cout << maximum(5, 5) << '\n';

    int number = 7;

    changeValue(number);

    std::cout << "After call: " << number << '\n';

    int number2 = 7;
    changeValueByReference(number2);
    std::cout << "After reference call: " << number2 << '\n';

    printText("Some text");

    std::cout << containsOnlyDigits("12345") << '\n';
    std::cout << containsOnlyDigits("12a45") << '\n';
    std::cout << containsOnlyDigits("") << '\n';

    return 0;
}