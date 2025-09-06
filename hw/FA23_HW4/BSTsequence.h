#ifndef BST_SEQUENCE
#define BST_SEQUENCE
#include <vector>
#include <iostream>
#include <algorithm>

class BST {
    struct Node {
        Node *left;
        Node *right;
        int val;
        Node(int val): left(nullptr), right(nullptr), val(val){} 
    };
    
private:
    Node *root=nullptr;
    void insert(Node *&root, int value);
    void remove(Node *root);
    int countNode(Node *root);
    bool compareTree(Node *root, Node *that);
    void pre(Node *root, std::vector<int>& v);
    int helper(std::vector<Node*> &v);
public:
    BST():root(nullptr){}
    BST(Node *root):root(root){}
    BST(int value) {insert(root, value);}
    BST(std::vector<int> insertSequence) {
        for (int val : insertSequence) {
            insert(root, val);
        }
    }
    void BSTSequence();
    void BSTSequenceIdiot();
    void BSTSequenceRecur();
    ~BST() {remove(root);};
};

#endif
