#include <iostream>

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

int main() {
    Node* root = nullptr;

    insert(root, 12);
    insert(root, -7);
    insert(root, 5);

    std::cout << "Root: " << root->key << '\n';

    destroy(root);

    return 0;
}