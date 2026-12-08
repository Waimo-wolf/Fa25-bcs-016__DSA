#include <iostream>
using namespace std;

// Each node stores a value, two child pointers, and its height
struct Node
{
    int key;
    Node* left;
    Node* right;
    int height;
};

// Return the height of a node
int height(Node* node)
{
    if (node == NULL)
        return 0;

    return node->height;
}

// Return the larger number
int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

// Calculate the balance factor
int getBalance(Node* node)
{
    if (node == NULL)
        return 0;

    return height(node->left) - height(node->right);
}

// Create a new node
Node* createNode(int value)
{
    Node* node = new Node;

    node->key = value;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;

    return node;
}

/*
    RIGHT ROTATION

    Before:

            30
           /
          20
         /
        10

    After:

          20
         /  \
        10   30

    This rotation fixes an LL imbalance.
*/
Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* temp = x->right;

    // Move y to the right of x
    x->right = y;

    // Attach the saved subtree
    y->left = temp;

    // Update heights after rotation
    y->height = 1 + maxValue(height(y->left),
                             height(y->right));

    x->height = 1 + maxValue(height(x->left),
                             height(x->right));

    // Return the new root
    return x;
}

/*
    LEFT ROTATION

    Before:

        10
          \
           20
             \
              30

    After:

          20
         /  \
        10   30

    This rotation fixes an RR imbalance.
*/
Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* temp = y->left;

    // Move x to the left of y
    y->left = x;

    // Attach the saved subtree
    x->right = temp;

    // Update heights after rotation
    x->height = 1 + maxValue(height(x->left),
                             height(x->right));

    y->height = 1 + maxValue(height(y->left),
                             height(y->right));

    // Return the new root
    return y;
}

// Insert a value and balance the tree when needed
Node* insert(Node* root, int value)
{
    // Create a node if the tree is empty
    if (root == NULL)
        return createNode(value);

    // Smaller values go to the left
    if (value < root->key)
        root->left = insert(root->left, value);

    // Larger values go to the right
    else if (value > root->key)
        root->right = insert(root->right, value);

    // Do not insert duplicate values
    else
        return root;

    // Update the height of the current node
    root->height = 1 + maxValue(height(root->left),
                                height(root->right));

    // Find the balance factor
    int balance = getBalance(root);

    // CASE 1: LL - Right rotation
    if (balance > 1 && value < root->left->key)
    {
        cout << "\nLL Rotation at node " << root->key << endl;

        /*
            Example:

                30
               /
              20
             /
            10

            Right rotation makes 20 the new root.
        */

        return rightRotate(root);
    }

    // CASE 2: RR - Left rotation
    if (balance < -1 && value > root->right->key)
    {
        cout << "\nRR Rotation at node " << root->key << endl;

        /*
            Example:

            10
              \
               20
                 \
                  30

            Left rotation makes 20 the new root.
        */

        return leftRotate(root);
    }

    // CASE 3: LR - Left rotation, then right rotation
    if (balance > 1 && value > root->left->key)
    {
        cout << "\nLR Rotation at node " << root->key << endl;

        /*
            Before:

                30
               /
              10
                \
                 20

            First rotate left at 10:

                30
               /
              20
             /
            10

            Then rotate right at 30:

                20
               /  \
              10   30
        */

        root->left = leftRotate(root->left);

        return rightRotate(root);
    }

    // CASE 4: RL - Right rotation, then left rotation
    if (balance < -1 && value < root->right->key)
    {
        cout << "\nRL Rotation at node " << root->key << endl;

        /*
            Before:

            10
              \
               30
              /
             20

            First rotate right at 30:

            10
              \
               20
                 \
                  30

            Then rotate left at 10:

                20
               /  \
              10   30
        */

        root->right = rightRotate(root->right);

        return leftRotate(root);
    }

    // Return the balanced subtree
    return root;
}

// Print root, left subtree, then right subtree
void preorder(Node* root)
{
    if (root == NULL)
        return;

    cout << root->key << " ";
    preorder(root->left);
    preorder(root->right);
}

// Print left subtree, root, then right subtree
void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    cout << root->key << " ";
    inorder(root->right);
}

// Display the tree sideways
// The right subtree appears above the root
void displayTree(Node* root, int space = 0)
{
    if (root == NULL)
        return;

    // Increase the space between tree levels
    space += 6;

    // Display the right subtree first
    displayTree(root->right, space);

    // Print the current node with spaces
    cout << endl;

    for (int i = 6; i < space; i++)
        cout << " ";

    cout << root->key
         << " (BF=" << getBalance(root) << ")";

    // Display the left subtree
    cout << endl;
    displayTree(root->left, space);
}

// Delete all nodes to free the memory
void deleteTree(Node* root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

// Main function
int main()
{
    // Store the values in the required insertion order
    int values[] = {
        110, 10, 20, 120, 100, 40,
        60, 50, 70, 80, 30, 90
    };

    // Calculate the number of values
    int size = sizeof(values) / sizeof(values[0]);

    // Start with an empty tree
    Node* root = NULL;

    // Insert values one by one
    for (int i = 0; i < size; i++)
    {
        cout << "\nInserting: " << values[i] << endl;

        root = insert(root, values[i]);
    }

    // Display the final AVL tree
    cout << "\n\n========== FINAL AVL TREE ==========" << endl;

    displayTree(root);

    // Display preorder traversal
    cout << "\n\nPreorder Traversal: ";
    preorder(root);

    // Display inorder traversal
    cout << "\nInorder Traversal: ";
    inorder(root);

    cout << endl;

    // Free the tree's memory
    deleteTree(root);

    return 0;
}
