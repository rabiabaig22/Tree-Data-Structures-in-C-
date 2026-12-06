#include <iostream>
using namespace std;

struct Node {
    int key; Node *left, *right;
    Node(int x): key(x), left(nullptr), right(nullptr) {}
};

Node* insert(Node* root, int x) {
    if (!root) return new Node(x);
    if (x < root->key) root->left = insert(root->left, x);
    else if (x > root->key) root->right = insert(root->right, x);
    return root;
}
bool search(Node* root, int x) {
    if (!root) return false;
    if (root->key == x) return true;
    return x < root->key ? search(root->left, x) : search(root->right, x);
}
Node* minimum(Node* root) {
    while (root && root->left) root = root->left;
    return root;
}
Node* removeNode(Node* root, int x) {
    if (!root) return nullptr;
    if (x < root->key) root->left = removeNode(root->left, x);
    else if (x > root->key) root->right = removeNode(root->right, x);
    else {
        if (!root->left) { Node* r = root->right; delete root; return r; }
        if (!root->right) { Node* l = root->left; delete root; return l; }
        Node* successor = minimum(root->right);
        root->key = successor->key;
        root->right = removeNode(root->right, successor->key);
    }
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
    for (int x : {50, 30, 70, 20, 40, 60, 80}) root = insert(root, x);
    cout << "Inorder: "; inorder(root);
    cout << "\nSearch 60: " << (search(root, 60) ? "Found" : "Not found");
    root = removeNode(root, 30);
    cout << "\nAfter deleting 30: "; inorder(root);
    cout << '\n'; destroy(root);
}
