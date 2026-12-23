#include <iostream>
#include <cstdlib>
#include <ctime>
#include "sorting.h"
using namespace std;

void copy_array(int* origin, int* copy, int n) {
    for (int i = 0; i < n; i++)
        copy[i] = origin[i];
}

void print_array(int* array, int n) {
    for (int i = 0; i < n && i < 10; i++) {
        cout << array[i] << " ";
    }
    if (n > 10) {
        cout << "...";
    }
    cout << endl;
}

int main() {
    srand(time(NULL));
    int n;
    cout << "Size array : "; cin >> n;
    if (!cin || n <= 0) {
        cout << "Size must be greater than 0" << endl;
        return 1;
    }
    int a, b;
    cout << "Range : "; cin >> a;
    a = abs(a);
    b = a * -1;
    int* origin = new int[n];
    int* copy   = new int[n];
    for (int i = 0; i < n; i++)
        origin[i] = rand() % (a - b + 1) + b;
    int number = origin[rand() % n];
    cout << "\nNumber for binary search :" << number;
    cout << "\nArray : ";
    print_array(origin, n);

    // Bubble
    copy_array(origin, copy, n);
    clock_t start = clock();
    bubbleSort(copy, n);
    clock_t end = clock();
    cout << "\nBubble : ";
    print_array(copy, n);
    cout << "Index of " << number << " : " << binarySearch(copy, n, number) << endl;
    cout << "Time: " << (end - start) / static_cast<double>(CLOCKS_PER_SEC) << " seconds\n";

    // Insertion
    copy_array(origin, copy, n);
    clock_t start1 = clock();
    insertionSort(copy, n);
    clock_t end1 = clock();
    cout << "\nInsertion sort : ";
    print_array(copy, n);
    cout << "Index of " << number << " : " << binarySearch(copy, n, number) << endl;
    cout << "Time: " << (end1 - start1) / static_cast<double>(CLOCKS_PER_SEC) << " seconds\n";

    // Merge
    copy_array(origin, copy, n);
    clock_t start2 = clock();
    mergeSort(copy, 0, n - 1);
    clock_t end2 = clock();
    cout << "\nMerge sort : ";
    print_array(copy, n);
    cout << "Index of " << number << " : " << binarySearch(copy, n, number) << endl;
    cout << "Time: " << (end2 - start2) / static_cast<double>(CLOCKS_PER_SEC) << " seconds\n";

    // Heap
    copy_array(origin, copy, n);
    clock_t start3 = clock();
    heapSort(copy, n);
    clock_t end3 = clock();
    cout << "\nHeap sort : ";
    print_array(copy, n);
    cout << "Index of " << number << " : " << binarySearch(copy, n, number) << endl;
    cout << "Time: " << (end3 - start3) / static_cast<double>(CLOCKS_PER_SEC) << " seconds\n";

    // Quick
    copy_array(origin, copy, n);
    clock_t start4 = clock();
    quickSort(copy, 0, n - 1);
    clock_t end4 = clock();
    cout << "\nQuick sort : ";
    print_array(copy, n);
    cout << "Index of " << number << " : " << binarySearch(copy, n, number) << endl;
    cout << "Time: " << (end4 - start4) / static_cast<double>(CLOCKS_PER_SEC) << " seconds\n";

    // Counting
    copy_array(origin, copy, n);
    int* arrayb = new int[n];
    clock_t start5 = clock();
    countingSort(copy, arrayb, n);
    clock_t end5 = clock();
    cout << "\nCounting sort : ";
    print_array(arrayb, n);
    cout << "Index of " << number << " : " << binarySearch(arrayb, n, number) << endl;
    cout << "Time: " << (end5 - start5) / static_cast<double>(CLOCKS_PER_SEC) << " seconds\n";

    delete[] origin;
    delete[] copy;
    delete[] arrayb;
}
