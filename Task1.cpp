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

// Normal bubble sort: n-1 passes, shrinking unsorted portion
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) {     // swap only if left > right
                swapInts(arr[j], arr[j + 1]);
                swapCount++;
            }
        }
        cout << "  Pass " << pass + 1 << ": "; printArr(arr, n); cout << "\n";
    }
}

// Optimized: stop after a pass with no swaps
void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - pass; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) {
                swapInts(arr[j], arr[j + 1]);
                swapCount++;
                swapped = true;
            }
        }
        cout << "  Pass " << pass + 1 << ": "; printArr(arr, n); cout << "\n";
        if (!swapped) {
            cout << "  No swaps in this pass -> array is sorted, stopping early\n";
            break;
        }
    }
}

void run(const char* title, void (*sortFn)(int[], int), const int src[], int n) {
    int work[10];
    for (int i = 0; i < n; i++) work[i] = src[i];   // fresh copy every time
    cmpCount = swapCount = 0;
    cout << title << " on "; printArr(src, n); cout << "\n";
    sortFn(work, n);
    cout << "  Result: "; printArr(work, n);
    cout << " | comparisons=" << cmpCount << " swaps=" << swapCount << "\n\n";
}

int main() {
    const int a[5] = { 6, 2, 4, 5, 1 };
    const int b[5] = { 1, 2, 4, 5, 6 };

    run("Normal bubble sort", bubbleSort, a, 5);
    run("Optimized bubble sort", bubbleSortOptimized, a, 5);
    run("Normal bubble sort", bubbleSort, b, 5);
    run("Optimized bubble sort", bubbleSortOptimized, b, 5);
    return 0;
}
