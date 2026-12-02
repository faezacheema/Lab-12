#include <iostream>
#include <string>
using namespace std;

long cmpCount = 0;    // comparisons between data values (incl. the failing one)
long shiftCount = 0;  // arr[j+1] = arr[j]; placing the key is NOT a shift

void printArr(const int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) cout << arr[i] << (i + 1 < n ? ", " : "");
    cout << "]";
}

void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        string moved = "";
        while (j >= 0) {                 // index check first: never read arr[-1]
            cmpCount++;
            if (arr[j] > key) {          // '>' (not '>=') keeps equal keys in order
                arr[j + 1] = arr[j];     // shift right
                shiftCount++;
                moved += to_string(arr[j]) + " ";
                j--;
            }
            else {
                break;                   // failed comparison stops the loop
            }
        }
        arr[j + 1] = key;                // place key in the gap
        cout << "  Key " << key << " | shifted: " << (moved.empty() ? "none " : moved)
            << "| "; printArr(arr, n); cout << "\n";
    }
}

void run(const char* label, const int src[], int n) {
    int work[10];
    for (int i = 0; i < n; i++) work[i] = src[i];
    cmpCount = shiftCount = 0;
    cout << label << ": "; printArr(src, n); cout << "\n";
    insertionSort(work, n);
    cout << "  Result: "; printArr(work, n);
    cout << " | comparisons=" << cmpCount << " shifts=" << shiftCount << "\n\n";
}

int main() {
    const int mixed[5] = { 6, 2, 4, 5, 1 };   // hand-trace this one
    const int sorted_[5] = { 1, 2, 4, 5, 6 };
    const int rev[5] = { 6, 5, 4, 2, 1 };
    const int nearly[5] = { 1, 2, 4, 3, 5 };

    run("Mixed", mixed, 5);
    run("Sorted", sorted_, 5);
    run("Reverse-sorted", rev, 5);
    run("Nearly sorted", nearly, 5);
    return 0;
}
