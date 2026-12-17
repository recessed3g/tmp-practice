#include <iostream>
#include <string>
#include <windows.h>

void printCharacters(const std::string& text) {
    std::cout << "Length: " << text.size() << '\n';

    if (text.empty()) {
        std::cout << "The string is empty\n";
        return;
    }

    for (std::size_t i = 0; i < text.size(); ++i) {
        std::cout << i << ": " << text[i] << '\n';
    }
}

void printAllSeparators(const std::string& text) {
    std::size_t position = text.find('|');

    while (position != std::string::npos) {
        std::cout << position << '\n';
        position = text.find('|', position + 1);
    }
}

void printTokens(const std::string& data) {
    if (data.empty()) {
        std::cout << "Empty sequence\n";
        return;
    }

    std::size_t start = 0;
    std::size_t number = 1;

    while (true) {
        std::size_t separator = data.find('|', start);

        std::string token = data.substr(
            start,
            separator == std::string::npos
                ? std::string::npos
                : separator - start
        );

        std::cout << number << ": [" << token << "]\n";

        if (separator == std::string::npos) {
            break;
        }

        start = separator + 1;
        ++number;
    }
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    printCharacters("12|-7|+5");

    std::string text = "12|34";
    std::size_t separator = text.find('|');

    if (separator == std::string::npos) {
        std::cout << "Separator not found\n";
    } else {
        std::cout << "Separator index: "
                  << separator << '\n';
    }

    std::string text3 = "12|-7|+5";

    std::size_t firstSeparator = text3.find('|');
    std::size_t secondSeparator =
        text3.find('|', firstSeparator + 1);

    std::string first =
        text3.substr(0, firstSeparator);

    std::string second =
        text3.substr(
            firstSeparator + 1,
            secondSeparator - firstSeparator - 1
        );

    std::string third =
        text3.substr(secondSeparator + 1);

    std::cout << "first: [" << first << "]\n";
    std::cout << "second: [" << second << "]\n";
    std::cout << "third: [" << third << "]\n";

    std::size_t start = 0;
    std::size_t length =
        separator == std::string::npos
            ? std::string::npos
            : separator - start;

    std::cout << "length: " << length << '\n';

    printAllSeparators("12|-7|+5|");

    printTokens("10||20|");

    std::size_t position = 3;
    std::string reason = "пустой элемент";

    std::string message =
        std::string("Ошибка в элементе №") +
        std::to_string(position) +
        ": " +
        reason +
        ".";

    std::cout << message << '\n';

    return 0;
}