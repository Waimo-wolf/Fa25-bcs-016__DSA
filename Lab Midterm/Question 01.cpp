#include <iostream>  // Allows us to use cout
using namespace std; // Allows us to write cout without std::

const int SIZE = 100; // Sets the maximum size of the stack

// This class creates a stack using an array
class Stack
{
private:
    int arr[SIZE];  // Stores the stack elements
    int topIndex;   // Stores the index of the top element

public:
    // Constructor: runs automatically when a stack is created
    Stack()
    {
        topIndex = -1; // -1 means the stack is empty
    }

    // Checks whether the stack is empty
    bool isEmpty()
    {
        return topIndex == -1;
    }

    // Checks whether the stack is full
    bool isFull()
    {
        return topIndex == SIZE - 1;
    }

    // Adds a new element to the top of the stack
    void push(int value)
    {
        // Do not insert if the stack is full
        if (isFull())
        {
            cout << "Stack is full!" << endl;
            return;
        }

        // Increase the top index and store the new value
        arr[++topIndex] = value;
    }

    // Removes and returns the top element
    int pop()
    {
        // Check whether the stack is empty
        if (isEmpty())
        {
            cout << "Stack is empty!" << endl;
            return -1;
        }

        // Return the top element and decrease the index
        return arr[topIndex--];
    }

    // Returns the top element without removing it
    int top()
    {
        // Check whether the stack is empty
        if (isEmpty())
        {
            return -1;
        }

        // Return the top element
        return arr[topIndex];
    }

    // Displays stack elements from top to bottom
    void display()
    {
        // Print a message if the stack is empty
        if (isEmpty())
        {
            cout << "Empty";
            return;
        }

        // Print elements starting from the top
        for (int i = topIndex; i >= 0; i--)
        {
            cout << arr[i] << " ";
        }
    }
};

// This class creates a queue using two stacks
class MyQueue
{
private:
    Stack s1, s2; // Creates exactly two stacks

public:
    // Adds an element to the queue
    void enqueue(int x)
    {
        // Check whether there is space for a new element
        if (s1.isFull())
        {
            cout << "Queue is full!" << endl;
            return;
        }

        // Move all elements from s1 to s2
        while (!s1.isEmpty())
        {
            s2.push(s1.pop());
        }

        // Insert the new element into s1
        s1.push(x);

        // Move the old elements back from s2 to s1
        while (!s2.isEmpty())
        {
            s1.push(s2.pop());
        }

        // Show which element was inserted
        cout << "Enqueued: " << x << endl;
    }

    // Removes and returns the front element
    int dequeue()
    {
        // Check whether the queue is empty
        if (isEmpty())
        {
            cout << "Queue is empty!" << endl;
            return -1;
        }

        // The oldest element is at the top of s1
        return s1.pop();
    }

    // Returns the front element without removing it
    int front()
    {
        // Check whether the queue is empty
        if (isEmpty())
        {
            cout << "Queue is empty!" << endl;
            return -1;
        }

        // The top of s1 contains the front element
        return s1.top();
    }

    // Checks whether the queue is empty
    bool isEmpty()
    {
        return s1.isEmpty();
    }

    // Displays the current queue and both stacks
    void display()
    {
        // Display the queue from front to rear
        cout << "Queue (front to rear): ";
        s1.display();
        cout << endl;

        // Display the first stack
        cout << "s1 (top to bottom): ";
        s1.display();
        cout << endl;

        // Display the second stack
        cout << "s2 (top to bottom): ";
        s2.display();
        cout << endl;
    }
};

// Program execution starts here
int main()
{
    // Create a queue object
    MyQueue q;

    // Insert 15 into the queue
    q.enqueue(15);
    q.display();

    // Insert 25 into the queue
    q.enqueue(25);
    q.display();

    // Insert 35 into the queue
    q.enqueue(35);
    q.display();

    // Remove the oldest element
    cout << "\nDequeued: " << q.dequeue() << endl;
    q.display();

    // Insert 45 into the queue
    q.enqueue(45);
    q.display();

    // Show the front element without removing it
    cout << "\nFront element: " << q.front() << endl;
    q.display();

    // Remove the next oldest element
    cout << "\nDequeued: " << q.dequeue() << endl;
    q.display();

    // End the program
    return 0;
}
