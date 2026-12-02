#include <iostream>
using namespace std;

long cmpCount = 0, swapCount = 0, shiftCount = 0;

void printArr(const int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) cout << arr[i] << (i + 1 < n ? ", " : "");
    cout << "]";
}
void swapInts(int& a, int& b) { int t = a; a = b; b = t; }

void bubbleSort(int arr[], int n) {
    for (int p = 0; p < n - 1; p++)
        for (int j = 0; j < n - 1 - p; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) { swapInts(arr[j], arr[j + 1]); swapCount++; }
        }
}
void bubbleSortOptimized(int arr[], int n) {
    for (int p = 0; p < n - 1; p++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - p; j++) {
            cmpCount++;
            if (arr[j] > arr[j + 1]) { swapInts(arr[j], arr[j + 1]); swapCount++; swapped = true; }
        }
        if (!swapped) break;
    }
}
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;
        for (int j = i + 1; j < n; j++) { cmpCount++; if (arr[j] < arr[m]) m = j; }
        if (m != i) { swapInts(arr[i], arr[m]); swapCount++; }
    }
}
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1;
        while (j >= 0) {
            cmpCount++;
            if (arr[j] > key) { arr[j + 1] = arr[j]; shiftCount++; j--; }
            else break;
        }
        arr[j + 1] = key;
    }
}
int partition(int arr[], int low, int high) {
    int pivot = arr[high], i = low - 1;
    for (int j = low; j < high; j++) {
        cmpCount++;
        if (arr[j] <= pivot) { i++; swapInts(arr[i], arr[j]); swapCount++; }
    }
    swapInts(arr[i + 1], arr[high]); swapCount++;
    return i + 1;
}
void quickSortRec(int arr[], int low, int high) {
    if (low < high) {
        int p = partition(arr, low, high);
        quickSortRec(arr, low, p - 1);
        quickSortRec(arr, p + 1, high);
    }
}
void quickSort(int arr[], int n) { quickSortRec(arr, 0, n - 1); }

// ---- verification (no library sorting) ----
bool isSorted(const int a[], int n) {
    for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return false;
    return true;
}
bool sameFrequencies(const int a[], const int b[], int n) {
    for (int i = 0; i < n; i++) {
        int ca = 0, cb = 0;
        for (int k = 0; k < n; k++) { if (a[k] == a[i]) ca++; if (b[k] == a[i]) cb++; }
        if (ca != cb) return false;
    }
    return true;
}

const int NUM = 5;
const char* names[NUM] = { "Bubble", "Bubble (opt)", "Selection", "Insertion", "Quick" };
void (*sorts[NUM])(int[], int) = { bubbleSort, bubbleSortOptimized, selectionSort,
                                  insertionSort, quickSort };

int main() {
    const int mixed[5] = { 6, 2, 4, 5, 1 }, sorted_[5] = { 1, 2, 4, 5, 6 },
        rev[5] = { 6, 5, 4, 2, 1 }, dup[5] = { 4, -1, 4, 2, -1 }, one[1] = { 7 };
    struct Test { const char* name; const int* data; int n; };
    Test tests[] = { {"Mixed", mixed, 5}, {"Already sorted", sorted_, 5},
                    {"Reverse sorted", rev, 5}, {"Repeated/negative", dup, 5},
                    {"Single {7}", one, 1}, {"Empty (n=0)", one, 0} };

    cout << "=========== CORRECTNESS TESTS ===========\n";
    for (const Test& t : tests)
        for (int a = 0; a < NUM; a++) {
            int* w = new int[t.n > 0 ? t.n : 1];      // valid allocation even when n=0
            for (int i = 0; i < t.n; i++) w[i] = t.data[i];
            sorts[a](w, t.n);
            bool ok = isSorted(w, t.n) && sameFrequencies(t.data, w, t.n);
            cout << (ok ? "PASS  " : "FAIL  ") << t.name << " / " << names[a] << "  -> ";
            printArr(w, t.n); cout << "\n";
            delete[] w;
        }

    cout << "\n=========== ELEMENT COMPARISONS / SWAPS / SHIFTS ===========\n";
    const int* in[3] = { mixed, sorted_, rev };
    const char* inName[3] = { "Mixed", "Sorted", "Reverse" };
    for (int k = 0; k < 3; k++) {
        cout << inName[k] << " "; printArr(in[k], 5); cout << "\n";
        for (int a = 0; a < NUM; a++) {
            int w[5];
            for (int i = 0; i < 5; i++) w[i] = in[k][i];
            cmpCount = swapCount = shiftCount = 0;
            sorts[a](w, 5);
            cout << "  " << names[a] << ": comparisons=" << cmpCount
                << " swaps=" << swapCount << " shifts=" << shiftCount << "\n";
        }
        cout << "\n";
    }
    return 0;
}
