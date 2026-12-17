#include <iostream>
#include <string>
#include <vector>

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

std::vector<std::string> splitTokens(
    const std::string& data
) {
    std::vector<std::string> tokens;

    if (data.empty()) {
        return tokens;
    }

    std::size_t start = 0;

    while (true) {
        std::size_t separator = data.find('|', start);

        tokens.push_back(
            data.substr(
                start,
                separator == std::string::npos
                    ? std::string::npos
                    : separator - start
            )
        );

        if (separator == std::string::npos) {
            break;
        }

        start = separator + 1;
    }

    return tokens;
}

std::string makeDiagnostic(std::size_t position,
                           const std::string& reason) {
    return std::string("Ошибка в элементе №") +
           std::to_string(position) +
           ": " +
           reason +
           ".";
}

int main() {
    const std::string data = "12|-7|+5";

    std::vector<std::string> tokens = splitTokens(data);

    std::size_t number = 1;

    for (const std::string& token : tokens) {
        if (token.empty()) {
            std::cout << makeDiagnostic(number, "пустой элемент")
                      << '\n';
            ++number;
            continue;
        }

        bool valid = true;
        std::size_t start = 0;

        if (token[0] == '+' || token[0] == '-') {
            start = 1;
        }

        if (start == token.size()) {
            valid = false;
        } else {
            for (std::size_t i = start; i < token.size(); ++i) {
                if (!isDigit(token[i])) {
                    valid = false;
                    break;
                }
            }
        }

        if (!valid) {
            std::cout << makeDiagnostic(number, "некорректное число")
                      << '\n';
        } else {
            std::cout << number << ": " << token << '\n';
        }

        ++number;
    }

    return 0;
}