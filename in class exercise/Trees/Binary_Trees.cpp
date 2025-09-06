#include <iostream>
#include <iomanip>
#include <queue>

// Define a struct for a BinaryTreeNode
struct BinaryTreeNode {
    int data;
    BinaryTreeNode* left;
    BinaryTreeNode* right;

    BinaryTreeNode(int value)
        : data(value), left(nullptr), right(nullptr) {}
};

// Function to display the binary tree structure (left to right)
void display(BinaryTreeNode* root, int level = 0) {
    if (root == nullptr) {
        return;
    }

    const int spacing = 4;

    // Print the right subtree
    display(root->right, level + 1);

    // Print the current node
    std::cout << std::setw(level * spacing) << " ";
    std::cout << root->data << std::endl;

    // Print the left subtree
    display(root->left, level + 1);
}

// Function to insert a value into a binary tree
BinaryTreeNode* insert(BinaryTreeNode* root, int value) {
    BinaryTreeNode *node = new BinaryTreeNode(value);
    if (root->left == nullptr) {
        root->left = node;
    } else if (root->right == nullptr) {
        root->right = node;
    } else {
        insert(root->left, value);
    }
    return node;
}

// Function to find a value in a binary tree
bool find(BinaryTreeNode* root, int value) {
    if (root == nullptr) { return false; }
    else if (root->data == value) { return true; }
    else {
        return find(root->left, value) or find(root->right, value);
    }
}

void deleteTree(BinaryTreeNode* root) {
    if (root->left != nullptr) { deleteTree(root->left); }
    if (root->right != nullptr) { deleteTree(root->right); }
    delete root;
}

int main() {
    BinaryTreeNode* root = new BinaryTreeNode(1);

    root->left = new BinaryTreeNode(2);
    root->right = new BinaryTreeNode(3);
    insert(root, 4);
    insert(root, 5);
    insert(root->right, 6);

    // play with the tree construction here add more elements to the tree

    // Display the binary tree structure (left to right)
    std::cout << "Binary Tree Structure:" << std::endl;
    display(root);

    // Insert a new value into the tree
    int insertValue = 8;
    insert(root, insertValue);
    std::cout << "After inserting value " << insertValue << ":" << std::endl;
    display(root);

    // Find and print a value in the tree
    int searchValue = 5;
    if (find(root, searchValue)) {
        std::cout << "Found value " << searchValue << " in the tree." << std::endl;
    } else {
        std::cout << "Value " << searchValue << " not found in the tree." << std::endl;
    }

    // Clean up memory (you would normally free the entire tree in a real program)
    deleteTree(root);

    return 0;
}
