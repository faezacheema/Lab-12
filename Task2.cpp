#include <iostream>
using namespace std;

long cmpCount = 0;   // comparisons between data values
long swapCount = 0;  // actual swaps

void printArr(const int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) cout << arr[i] << (i + 1 < n ? ", " : "");
    cout << "]";
}

void swapInts(int& a, int& b) { int t = a; a = b; b = t; }

void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;                         // index of smallest so far
        for (int j = i + 1; j < n; j++) {
            cmpCount++;
            if (arr[j] < arr[minIdx]) minIdx = j;
        }
        if (minIdx != i) {                      // swap only if minimum is elsewhere
            swapInts(arr[i], arr[minIdx]);
            swapCount++;
        }
        cout << "  Pass " << i + 1 << " (min at index " << minIdx << "): ";
        printArr(arr, n); cout << "\n";
    }
}

void run(const int src[], int n) {
    int work[10];
    for (int i = 0; i < n; i++) work[i] = src[i];   // fresh copy
    cmpCount = swapCount = 0;
    cout << "Selection sort on "; printArr(src, n); cout << "\n";
    selectionSort(work, n);
    cout << "  Result: "; printArr(work, n);
    cout << " | comparisons=" << cmpCount << " swaps=" << swapCount << "\n\n";
}

int main() {
    const int a[5] = { 6, 2, 4, 5, 1 };
    const int b[5] = { 1, 2, 4, 5, 6 };
    run(a, 5);
    run(b, 5);
    return 0;
}
