#include "BSTsequence.h"

void BST::insert(Node *&root, int value) {
    if(root==nullptr) {
        root = new Node(value);
        return;
    }
    if (value < root->val) insert(root->left, value);
    else if (value > root->val) insert(root->right, value);
}

void BST::remove(Node *root) {
    if(!root) return;
    remove(root->left);
    remove(root->right);
    delete(root);
}

void BST::BSTSequence() {

}

void BST::BSTSequenceRecur(){
    if (root == nullptr) {
        std::cout << "Empty Tree!" << std::endl;
    }
    std::vector<Node*> v;
    v.push_back(root);
    std::cout << "Num: " << helper(v) << std::endl;
}

int BST::helper(std::vector<Node*> &v) {
    if (v.empty()) {
        return 1;
    }

    int ans = 0;
    for (auto i = 0; i < v.size(); i++) {
        Node *node = *v.begin();
        v.erase(v.begin());
        std::vector<Node*> temp(v.begin(), v.end());
        if (node->left != nullptr) v.push_back(node->left);
        if (node->right != nullptr) v.push_back(node->right);
        ans += helper(v);
        v = std::move(temp);
        v.push_back(node);
    }
    return ans;
}

void BST::BSTSequenceIdiot() {
    int count = 0;
    std::vector<int> v1;
    pre(root, v1);
    std::sort(v1.begin(), v1.end());
    do {
        if (v1[0] == root->val) {
            BST newTree = BST(v1);
            if (compareTree(root, newTree.root)) {
                count++;
            }
        }
    } while (std::next_permutation(v1.begin(), v1.end()));
    std::cout << "Num: " << count << std::endl;
}

void BST::pre(Node *root, std::vector<int>& v) {
    if (root == nullptr) {
        return;
    }
    v.push_back(root->val);
    pre(root->left, v);
    pre(root->right, v);
}

int BST::countNode(Node *root) {
    if (root == nullptr) {
        return 0;
    }
    return 1 + countNode(root->left) + countNode(root->right);
}

bool BST::compareTree(Node *root, Node *that) {
    if (root == nullptr and that == nullptr) {
        return true;
    } else if (root == nullptr or that == nullptr) {
        return false;
    } else if (root->val != that->val) {
        return false;
    } else {
        return compareTree(root->left, that->left) and compareTree(root->right, that->right);
    }
}

int main(){
    std::vector<int> v0 = {4,2,1,3,6,5,7};
    BST tree = BST(v0);
    tree.BSTSequenceRecur();
    return 0;
}
