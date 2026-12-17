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

long long subtreeSum(const Node* node) {
    if (node == nullptr) {
        return 0;
    }

    return static_cast<long long>(node->key)
         + subtreeSum(node->left)
         + subtreeSum(node->right);
}

int main() {
    Node* root = nullptr;

    insert(root, 12);
    insert(root, -7);
    insert(root, 5);

    long long leftSum = subtreeSum(root->left);
    long long rightSum = subtreeSum(root->right);

    std::cout << "Left subtree sum: " << leftSum << '\n';
    std::cout << "Right subtree sum: " << rightSum << '\n';

    destroy(root);

    return 0;
}
