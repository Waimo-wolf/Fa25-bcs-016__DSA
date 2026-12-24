#include <iostream>
#include <fstream>
using namespace std;

struct Node {
    int data;
    Node *left, *right;
    Node(int v) : data(v), left(NULL), right(NULL) {}
};

Node* insertNode(Node* root, int v) {
    if (root == NULL) return new Node(v);
    if (v < root->data) root->left = insertNode(root->left, v);
    else if (v > root->data) root->right = insertNode(root->right, v);
    return root;
}

void inorder(Node* root) {
    if (root == NULL) return;
    inorder(root->left);
    cout << root->data << " ";
    inorder(root->right);
}

bool searchNode(Node* root, int v) {
    if (root == NULL) return false;
    if (root->data == v) return true;
    return v < root->data ? searchNode(root->left, v) : searchNode(root->right, v);
}

Node* deleteNode(Node* root, int v) {
    if (root == NULL) return NULL;
    if (v < root->data) root->left = deleteNode(root->left, v);
    else if (v > root->data) root->right = deleteNode(root->right, v);
    else {
        if (root->left == NULL) {          // leaf or right child only
            Node* child = root->right;
            delete root;
            return child;
        }
        if (root->right == NULL) {         // left child only
            Node* child = root->left;
            delete root;
            return child;
        }
        Node* succ = root->right;          // two children: inorder successor
        while (succ->left != NULL) succ = succ->left;
        root->data = succ->data;
        root->right = deleteNode(root->right, succ->data);
    }
    return root;
}

int main() {
    ifstream file("terminal_data.txt");
    if (!file) { cout << "Cannot open terminal_data.txt" << endl; return 1; }

    Node* root = NULL;
    int x;
    while (file >> x) root = insertNode(root, x);

    cout << "Inorder: ";
    inorder(root);
    cout << "\nSearch 40: " << (searchNode(root, 40) ? "Present" : "Not present") << endl;

    int keys[] = {90, 24, 50};
    for (int i = 0; i < 3; i++) {
        root = deleteNode(root, keys[i]);
        cout << "After deleting " << keys[i] << ": ";
        inorder(root);
        cout << endl;
    }
    return 0;
}
