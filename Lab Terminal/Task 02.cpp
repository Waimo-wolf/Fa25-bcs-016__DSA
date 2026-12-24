#include <iostream>
#include <fstream>
using namespace std;

const int SIZE = 7;

struct Node {
    int key;
    Node* next;
};

Node* table[SIZE] = {NULL};

void insertKey(int key) {
    int i = key % SIZE;
    Node* n = new Node{key, NULL};
    if (table[i] == NULL) { table[i] = n; return; }
    Node* t = table[i];
    while (t->next != NULL) t = t->next;
    t->next = n;
}

void display() {
    for (int i = 0; i < SIZE; i++) {
        cout << i << ": ";
        for (Node* t = table[i]; t != NULL; t = t->next) cout << t->key << " -> ";
        cout << "NULL" << endl;
    }
}

bool searchKey(int key) {
    for (Node* t = table[key % SIZE]; t != NULL; t = t->next)
        if (t->key == key) return true;
    return false;
}

bool deleteKey(int key) {
    int i = key % SIZE;
    Node *t = table[i], *prev = NULL;
    while (t != NULL && t->key != key) { prev = t; t = t->next; }
    if (t == NULL) return false;
    if (prev == NULL) table[i] = t->next;
    else prev->next = t->next;
    delete t;
    return true;
}

int main() {
    ifstream file("terminal_data.txt");
    if (!file) { cout << "Cannot open terminal_data.txt" << endl; return 1; }

    int x;
    while (file >> x) insertKey(x);

    cout << "Hash Table:" << endl;
    display();
    cout << "\nSearch 80: " << (searchKey(80) ? "Found" : "Not found") << endl;
    cout << "Delete 32: " << (deleteKey(32) ? "Deleted" : "Not found") << endl;
    cout << "\nHash Table after deletion:" << endl;
    display();
    return 0;
}
