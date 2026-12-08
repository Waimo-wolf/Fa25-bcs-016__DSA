#include <iostream> 
#include <vector> 
#include <string> 
using namespace std; 
struct Plane { 
string name; 
int priority; 
}; 
class MinHeap { 
private: 
    vector<Plane> heap; 
    // Swap two planes 
    void swapPlanes(int i, int j) { 
        Plane temp = heap[i]; 
        heap[i] = heap[j]; 
        heap[j] = temp; 
    } 
    // Determine swapping priority 
    bool hasHigherPriority(int i, int j) { 
        return heap[i].priority < heap[j].priority; 
    } 
    // Maintain Min Heap after insertion 
    void heapifyUp(int index) { 
        while (index > 0) { 
            int parent = (index - 1) / 2; 
            if (hasHigherPriority(index, parent)) { 
                swapPlanes(index, parent); 
                index = parent; 
            } 
            else { 
                break; 
            } 
        } 
    } 
    // Maintain Min Heap after deletion 
    void heapifyDown(int index) { 
        int size = heap.size(); 
        while (true) { 
            int smallest = index; 
            int left = 2 * index + 1; 
            int right = 2 * index + 2; 
            if (left < size && 
                hasHigherPriority(left, smallest)) { 
                smallest = left; 
            } 
            if (right < size && 
                hasHigherPriority(right, smallest)) { 
                smallest = right; 
            } 
            if (smallest != index) { 
                swapPlanes(index, smallest); 
                index = smallest; 
            } 
            else { 
                break; 
            } 
        } 
    } 
public: 
    // Insert a plane into Min Heap 
    void insert(string name, int priority) { 
        Plane p; 
        p.name = name; 
        p.priority = priority; 
        heap.push_back(p); 
        heapifyUp(heap.size() - 1); 
    } 
    // Remove highest-priority plane 
    Plane deleteMin() { 
        if (heap.empty()) { 
            cout << "Heap is empty!\n"; 
            return {"None", -1}; 
        } 
        Plane minPlane = heap[0]; 
        heap[0] = heap.back(); 
        heap.pop_back(); 
        if (!heap.empty()) { 
            heapifyDown(0); 
        } 
        return minPlane; 
    } 
    // Display Min Heap in tree format 
    void displayTree() { 
        if (heap.empty()) { 
            cout << "Heap is empty!\n"; 
            return; 
        } 
        int level = 0; 
        int index = 0; 
        int size = heap.size(); 
        while (index < size) { 
            int nodes = 1 << level; 
            for (int i = 0; i < nodes && index < size; i++) { 
                cout << heap[index].name 
                     << "(" << heap[index].priority << ") "; 
                index++; 
            } 
            cout << endl; 
            level++; 
        } 
    } 
    // Display heap array 
    void displayHeap() { 
        for (int i = 0; i < heap.size(); i++) { 
            cout << heap[i].priority << " "; 
        } 
        cout << endl; 
    } 
    // Display landing order 
    void landingOrder() { 
        MinHeap temp = *this; 
        while (!temp.heap.empty()) { 
            Plane p = temp.deleteMin(); 
            cout << p.priority << " "; 
        } 
        cout << endl; 
    } 
}; 
int main() { 
    int values[] = { 
        37, 105, 41, 87, 313, 
        76, 225, 198, 76, 115 
    }; 
    int n = 10; 
    string criteria[] = { 
        "Fuel Priority", 
        "Time / Distance Priority", 
        "Passenger Count Priority" 
    }; 
    for (int c = 0; c < 3; c++) { 
        cout << "\n" << criteria[c] << "\n"; 
        MinHeap airport; 
        // Insert planes 
        for (int i = 0; i < n; i++) { 
            airport.insert("Plane" + to_string(i + 1), 
                           values[i]); 
        } 
        cout << "\nMin Heap (Array): "; 
        airport.displayHeap(); 
        cout << "\nMin Heap (Tree):\n"; 
        airport.displayTree(); 
        cout << "\nLanding Order: "; 
        airport.landingOrder(); 
    } 
    return 0; 
} 