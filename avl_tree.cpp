#include <iostream>
#include <algorithm>
using namespace std;

struct Node {
    int key, height; Node *left, *right;
    Node(int x): key(x), height(1), left(nullptr), right(nullptr) {}
};
int h(Node* n) { return n ? n->height : 0; }
int balance(Node* n) { return n ? h(n->left) - h(n->right) : 0; }
void update(Node* n) { n->height = 1 + max(h(n->left), h(n->right)); }

Node* rotateRight(Node* y) {
    Node* x = y->left; Node* t = x->right;
    x->right = y; y->left = t; update(y); update(x); return x;
}
Node* rotateLeft(Node* x) {
    Node* y = x->right; Node* t = y->left;
    y->left = x; x->right = t; update(x); update(y); return y;
}
Node* insert(Node* root, int key) {
    if (!root) return new Node(key);
    if (key < root->key) root->left = insert(root->left, key);
    else if (key > root->key) root->right = insert(root->right, key);
    else return root;

    update(root);
    int b = balance(root);
    if (b > 1 && key < root->left->key) return rotateRight(root);          // LL
    if (b < -1 && key > root->right->key) return rotateLeft(root);         // RR
    if (b > 1 && key > root->left->key) { root->left = rotateLeft(root->left); return rotateRight(root); } // LR
    if (b < -1 && key < root->right->key) { root->right = rotateRight(root->right); return rotateLeft(root); } // RL
    return root;
}
void inorder(Node* r) {
    if (!r) return;
    inorder(r->left); cout << r->key << ' '; inorder(r->right);
}
void destroy(Node* r) {
    if (!r) return;
    destroy(r->left); destroy(r->right); delete r;
}
int main() {
    Node* root = nullptr;
    for (int x : {10, 20, 30, 40, 50, 25}) root = insert(root, x);
    cout << "AVL inorder: "; inorder(root); cout << '\n';
    destroy(root);
}
