#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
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

bool parseInteger(const std::string& token, int& result) {
    if (token.empty()) {
        return false;
    }

    std::size_t start = 0;

    if (token[0] == '+' || token[0] == '-') {
        if (token.size() == 1) {
            return false;
        }
        start = 1;
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i])) {
            return false;
        }
    }

    try {
        result = std::stoi(token);
    } catch (const std::exception&) {
        return false;
    }

    return true;
}

bool parseSequence(const std::string& data,
                   std::vector<int>& values,
                   std::string& error) {
    values.clear();

    if (data.empty()) {
        return true;
    }

    std::vector<std::string> tokens = splitTokens(data);

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        if (tokens[i].empty()) {
            error = makeDiagnostic(i + 1, "пустой элемент");
            return false;
        }

        int value = 0;
        if (!parseInteger(tokens[i], value)) {
            error = makeDiagnostic(i + 1, "некорректное целое число");
            return false;
        }

        values.push_back(value);
    }

    return true;
}

struct Node {
    int key;
    Node* left;
    Node* right;

    explicit Node(int value)
        : key(value), left(nullptr), right(nullptr) {}
};

void insert(Node*& node, int value) {
    if (node == nullptr) {
        node = new Node(value);
        return;
    }

    if (value < node->key) {
        insert(node->left, value);
    } else if (value > node->key) {
        insert(node->right, value);
    }
}

void destroy(Node* node) {
    if (node == nullptr) {
        return;
    }

    destroy(node->left);
    destroy(node->right);
    delete node;
}

long long subtreeSum(const Node* node) {
    if (node == nullptr) {
        return 0;
    }

    return static_cast<long long>(node->key)
         + subtreeSum(node->left)
         + subtreeSum(node->right);
}

void inorderPrint(const Node* node) {
    if (node == nullptr) {
        return;
    }

    inorderPrint(node->left);
    std::cout << node->key << ' ';
    inorderPrint(node->right);
}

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

    std::vector<int> values;
    std::string error;

    if (!parseSequence(content, values, error)) {
        std::cerr << error << '\n';
        return 1;
    }

    Node* root = nullptr;

    for (int v : values) {
        insert(root, v);
    }

    std::cout << "inorder: ";
    inorderPrint(root);
    std::cout << '\n';

    if (root != nullptr) {
        long long leftSum = subtreeSum(root->left);
        long long rightSum = subtreeSum(root->right);

        std::cout << "Root: " << root->key << '\n';
        std::cout << "Left sum: " << leftSum << '\n';
        std::cout << "Right sum: " << rightSum << '\n';
    }

    destroy(root);

    return 0;
}