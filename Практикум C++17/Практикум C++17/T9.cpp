#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

bool readFileToString(const std::string& filename,
                      std::string& content) {
    std::ifstream input(filename);

    if (!input) {
        return false;
    }

    std::ostringstream buffer;
    buffer << input.rdbuf();

    if (input.bad()) {
        return false;
    }

    content = buffer.str();

    while (!content.empty() &&
           (content.back() == '\n' || content.back() == '\r')) {
        content.pop_back();
           }

    return true;
}

int main() {
    std::string content;

    if (!readFileToString("data.txt", content)) {
        std::cerr << "Не удалось открыть файл\n";
        return 1;
    }

    std::cout << "File content: [" << content << "]\n";

    return 0;
}