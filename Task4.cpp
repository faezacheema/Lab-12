#include <iostream>
using namespace std;

long cmpCount = 0;   // comparisons of arr[j] with the pivot

void printArr(const int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) cout << arr[i] << (i + 1 < n ? ", " : "");
    cout << "]";
}

void swapInts(int& a, int& b) { int t = a; a = b; b = t; }

int partition(int arr[], int low, int high) {
    int pivot = arr[high];       // 1. save pivot
    int i = low - 1;             //    i = end of the "<= pivot" zone
    cout << "  partition(low=" << low << ", high=" << high << ", pivot=" << pivot << ")\n";
    for (int j = low; j < high; j++) {   // 2. scan j from low to high-1
        cmpCount++;
        bool small = (arr[j] <= pivot);
        if (small) {
            i++;
            swapInts(arr[i], arr[j]);
        }
        cout << "    j=" << j << " arr[j]=" << (small ? arr[i] : arr[j])
            << (small ? " <= " : " >  ") << pivot << " -> i=" << i << "  ";
        printArr(arr, high + 1); cout << "\n";
    }
    swapInts(arr[i + 1], arr[high]);     // 3. pivot into its final place
    return i + 1;
}

void quickSort(int arr[], int low, int high) {
    if (low < high) {                    // base case: 0 or 1 element
        int p = partition(arr, low, high);
        cout << "  After partition: ";
        for (int k = 0; k <= high; k++) {
            if (k == p) cout << "{" << arr[k] << "} ";   // {x} = final position
            else cout << arr[k] << " ";
        }
        cout << "\n  pivot value " << arr[p] << ", pivot index " << p
            << " | left [" << low << ".." << p - 1 << "], right ["
            << p + 1 << ".." << high << "]\n\n";
        quickSort(arr, low, p - 1);      // pivot excluded
        quickSort(arr, p + 1, high);     // pivot excluded
    }
}

void run(const int src[], int n) {
    int work[10];
    for (int i = 0; i < n; i++) work[i] = src[i];
    cmpCount = 0;
    cout << "Quick sort on "; printArr(src, n); cout << "\n";
    quickSort(work, 0, n - 1);           // signed int indices
    cout << "Result: "; printArr(work, n);
    cout << " | comparisons=" << cmpCount << "\n";
    cout << "-----------------------------------------------\n\n";
}

int main() {
    const int demo[5] = { 6, 2, 4, 5, 3 };
    const int s1[5] = { 1, 2, 3, 4, 5 };
    const int s2[5] = { 5, 4, 3, 2, 1 };
    const int s3[5] = { 3, 3, 3, 3, 3 };
    run(demo, 5);
    run(s1, 5);
    run(s2, 5);
    run(s3, 5);

    // boundary: n = 0 -> low = 0, high = -1, must return without touching arr
    int* empty = new int[1];
    quickSort(empty, 0, -1);
    cout << "Empty array (n=0): quickSort(arr, 0, -1) returned safely\n";
    delete[] empty;
    return 0;
}
