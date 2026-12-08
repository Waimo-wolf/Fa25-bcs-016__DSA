#include <iostream>  // Allows us to print output
using namespace std; // Allows us to use cout directly

// This structure represents one linked list node
struct Node
{
    int data;   // Stores the value of the node
    Node* next; // Points to the next node
};

// Inserts a new node at the end of the list
void insertEnd(Node*& head, int value)
{
    // Create a new node
    Node* newNode = new Node;

    // Store the given value
    newNode->data = value;

    // The new node initially points to NULL
    newNode->next = NULL;

    // If the list is empty, make this the first node
    if (head == NULL)
    {
        head = newNode;
        return;
    }

    // Start from the first node
    Node* temp = head;

    // Move until the last node is found
    while (temp->next != NULL)
    {
        temp = temp->next;
    }

    // Connect the last node to the new node
    temp->next = newNode;
}

// Displays the linked list
void display(Node* head)
{
    // Start from the first node
    Node* temp = head;

    // Visit every node until NULL is reached
    while (temp != NULL)
    {
        // Print the current node's value
        cout << temp->data << " -> ";

        // Move to the next node
        temp = temp->next;
    }

    // Show the end of the list
    cout << "NULL" << endl;
}

// Finds the middle node using slow and fast pointers
Node* findMiddle(Node* head)
{
    // Return NULL if the list is empty
    if (head == NULL)
    {
        return NULL;
    }

    // Both pointers start at the first node
    Node* slow = head;
    Node* fast = head;

    // Continue while fast can move two steps
    while (fast != NULL && fast->next != NULL)
    {
        // Slow moves forward by one node
        slow = slow->next;

        // Fast moves forward by two nodes
        fast = fast->next->next;
    }

    // Slow now points to the middle node
    return slow;
}

// Checks whether the linked list contains a cycle
bool hasCycle(Node* head)
{
    // Both pointers start at the first node
    Node* slow = head;
    Node* fast = head;

    // Continue while fast can move two steps
    while (fast != NULL && fast->next != NULL)
    {
        // Move slow by one node
        slow = slow->next;

        // Move fast by two nodes
        fast = fast->next->next;

        // If both pointers meet, a cycle exists
        if (slow == fast)
        {
            return true;
        }
    }

    // Fast reached the end, so there is no cycle
    return false;
}

// Deletes a normal linked list
void deleteList(Node* head)
{
    // Continue until all nodes are deleted
    while (head != NULL)
    {
        // Save the current node
        Node* temp = head;

        // Move head to the next node
        head = head->next;

        // Delete the saved node
        delete temp;
    }
}

// Main function: program execution starts here
int main()
{
    // Start with an empty linked list
    Node* head = NULL;

    // Insert the seven values into the list
    insertEnd(head, 10);
    insertEnd(head, 20);
    insertEnd(head, 30);
    insertEnd(head, 40);
    insertEnd(head, 50);
    insertEnd(head, 60);
    insertEnd(head, 70);

    // Display the original linked list
    cout << "Linked List:" << endl;
    display(head);

    // Find the middle node
    Node* middle = findMiddle(head);

    // Print the middle node's value
    if (middle != NULL)
    {
        cout << "Middle Node: " << middle->data << endl;
    }
    else
    {
        cout << "List is empty." << endl;
    }

    // Check whether the original list has a cycle
    if (hasCycle(head))
    {
        cout << "Cycle detected in normal list." << endl;
    }
    else
    {
        cout << "No cycle in normal list." << endl;
    }

    // Start from the first node
    Node* last = head;

    // Move to the last node
    while (last->next != NULL)
    {
        last = last->next;
    }

    // Find the node containing 30
    Node* target = head->next->next;

    // Connect the last node (70) back to node 30
    last->next = target;

    // Check the list again for a cycle
    if (hasCycle(head))
    {
        cout << "Cycle detected after connecting last node to 30."
             << endl;
    }
    else
    {
        cout << "No cycle detected." << endl;
    }

    // Remove the cycle before deleting the nodes
    last->next = NULL;

    // Delete all nodes and free the memory
    deleteList(head);

    // End the program
    return 0;
}
