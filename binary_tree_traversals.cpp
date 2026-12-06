#include <iostream>
#include <queue>
using namespace std;

struct Node {
    int data; Node *left, *right;
    Node(int x): data(x), left(nullptr), right(nullptr) {}
};

void preorder(Node* r) {
    if (!r) return;
    cout << r->data << ' '; preorder(r->left); preorder(r->right);
}
void inorder(Node* r) {
    if (!r) return;
    inorder(r->left); cout << r->data << ' '; inorder(r->right);
}
void postorder(Node* r) {
    if (!r) return;
    postorder(r->left); postorder(r->right); cout << r->data << ' ';
}
void levelOrder(Node* r) {
    if (!r) return;
    queue<Node*> q; q.push(r);
    while (!q.empty()) {
        Node* n = q.front(); q.pop(); cout << n->data << ' ';
        if (n->left) q.push(n->left);
        if (n->right) q.push(n->right);
    }
}
void destroy(Node* r) {
    if (!r) return;
    destroy(r->left); destroy(r->right); delete r;
}

int main() {
    Node* root = new Node(1);
    root->left = new Node(2); root->right = new Node(3);
    root->left->left = new Node(4); root->left->right = new Node(5);
    cout << "Preorder: "; preorder(root);
    cout << "\nInorder: "; inorder(root);
    cout << "\nPostorder: "; postorder(root);
    cout << "\nLevel order: "; levelOrder(root);
    cout << '\n';
    destroy(root);
}
