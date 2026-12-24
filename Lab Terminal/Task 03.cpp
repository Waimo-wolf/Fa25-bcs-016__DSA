#include <iostream>
#include <fstream>
using namespace std;

void mergeParts(int a[], int low, int mid, int high) {
    int temp[10];
    int i = low, j = mid + 1, k = 0;
    while (i <= mid && j <= high) temp[k++] = (a[i] <= a[j]) ? a[i++] : a[j++];
    while (i <= mid) temp[k++] = a[i++];
    while (j <= high) temp[k++] = a[j++];
    for (int m = 0; m < k; m++) a[low + m] = temp[m];
}

void mergeSort(int a[], int low, int high) {
    if (low >= high) return;
    int mid = (low + high) / 2;
    mergeSort(a, low, mid);
    mergeSort(a, mid + 1, high);
    mergeParts(a, low, mid, high);
}

void display(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

int main() {
    ifstream file("terminal_data.txt");
    if (!file) { cout << "Cannot open terminal_data.txt" << endl; return 1; }

    int a[10], n = 0;
    while (n < 10 && file >> a[n]) n++;

    cout << "Original array: ";
    display(a, n);
    mergeSort(a, 0, n - 1);
    cout << "Sorted array:   ";
    display(a, n);
    return 0;
}
