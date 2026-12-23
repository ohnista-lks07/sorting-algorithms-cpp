#include <cassert>
#include <iostream>
#include "sorting.h"
using namespace std;

void check(const int* input, const int* expected, int n) {
    int* a = new int[n];
    int* b = new int[n];
    for (int method = 0; method < 6; method++) {
        for (int i = 0; i < n; i++) {
            a[i] = input[i];
        }
        if (method == 0) bubbleSort(a, n);
        if (method == 1) insertionSort(a, n);
        if (method == 2) mergeSort(a, 0, n - 1);
        if (method == 3) heapSort(a, n);
        if (method == 4) quickSort(a, 0, n - 1);
        if (method == 5) countingSort(a, b, n);
        int* result = (method == 5) ? b : a;
        for (int i = 0; i < n; i++) {
            assert(result[i] == expected[i]);
        }
    }
    delete[] a;
    delete[] b;
}

int main() {
    int one[] = {7};
    check(one, one, 1);

    int sorted[] = {1, 2, 3, 4, 5};
    int reversed[] = {5, 4, 3, 2, 1};
    check(sorted, sorted, 5);
    check(reversed, sorted, 5);

    int repeats[] = {3, 1, 3, 2, 1, 3};
    int repeatsSorted[] = {1, 1, 2, 3, 3, 3};
    check(repeats, repeatsSorted, 6);

    int negative[] = {0, -5, 12, -1, 7};
    int negativeSorted[] = {-5, -1, 0, 7, 12};
    check(negative, negativeSorted, 5);

    assert(binarySearch(negativeSorted, 5, 7) == 3);
    assert(binarySearch(negativeSorted, 5, -5) == 0);
    assert(binarySearch(negativeSorted, 5, 100) == -1);

    cout << "All tests passed" << endl;
}
