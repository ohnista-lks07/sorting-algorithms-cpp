#include <climits>
#include <utility>
#include "sorting.h"
using namespace std;

void bubbleSort(int* array, int n) {
    for (int i = 1; i < n; i++) {
        for (int j = 0; j < n - i; j++) {
            if (array[j] > array[j + 1]) { //зростання >
                int a = array[j];
                array[j] = array[j + 1];
                array[j + 1] = a;
            }
        }
    }
}

void insertionSort(int* array, int n) {
    for (int j = 1; j < n; j++) {
        int main_number = array[j];
        int index = j - 1;
        while (index >= 0 && array[index] > main_number) { // змінювати >< спадання зростання
            array[index + 1] = array[index];
            index = index - 1;
        }
        array[index + 1] = main_number;
    }
}

void merge(int* array, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    int* L = new int[n1 + 1]; // кількість у масивах
    int* R = new int[n2 + 1];
    for (int i = 0; i < n1; i++)
        L[i] = array[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = array[mid + 1 + j];
    L[n1] = INT_MAX; // і змінємо для спадання - ми шукаємо ж максимум
    R[n2] = INT_MAX; // аби перевіряти, якщо елементи підмасиву закінчаться
    int i = 0, j = 0;
    for (int k = left; k <= right; k++) {
        if (L[i] <= R[j]) { //зміна знаку < - зростання, >- спадання
            array[k] = L[i];
            i++;
        } else {
            array[k] = R[j];
            j++;
        }
    }
    delete[] L;
    delete[] R;
}

void mergeSort(int* array, int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSort(array, left, mid); //+
        mergeSort(array, mid + 1, right);
        merge(array, left, mid, right);
    }
}

void buildHeap(int* array, int n) {
    for (int i = n/2 - 1; i >= 0; i--) {
        heapify(array, n, i);
    }
}

void heapify(int* array, int n, int i) { //+++
    int father = i;
    int left_child = 2*i + 1;
    int right_child = 2*i + 2;
    if (left_child < n && array[left_child] > array[father]) { // <
        father = left_child; //батьком стає один з синів, якщо вони більші
    }
    if (right_child < n && array[right_child] > array[father]) { // <
        father = right_child;
    }
    if (father != i) { // якщо батько змінився
        swap(array[i], array[father]);
        heapify(array, n, father); // до того моменту поки купа не буде відсортована, тобто батько не зміниться
    }
}

void heapSort(int* array, int n) {
    buildHeap(array, n);
    for (int i = n - 1; i > 0; i--) {
        swap(array[0], array[i]); // батько є ж максимальним елементом купки тому для зростання переновимо його в кінець масиву
        heapify(array, i, 0); //зміна розміру дерева і знову сортування
    }
}

int partition(int* array, int start, int end) {
    int x = array[end];
    int i = start - 1;
    for (int j = start; j < end; j++) {
        if (array[j] <= x) { //>=
            i++;
            swap(array[i], array[j]);
        }
    }
    swap(array[i+1], array[end]);
    return i+1;
}

void quickSort(int* array, int start, int end) {
    if ( start < end ) {
        int end2 = partition(array, start,end);
        quickSort(array, start, end2-1);
        quickSort(array, end2+1, end);
    }
}

void countingSort(int* array, int* new_array, int n) {
    int max = array[0];
    int min = array[0];
    for (int i = 1; i < n; i++) {
        if (array[i] > max) {
            max = array[i];
        }
        if (array[i] < min) {
            min = array[i];
        }
    }
    int range = max - min + 1;
    int* C = new int[range];
    for (int c = 0; c < range; c++){
        C[c] = 0;
    }
    for (int j = 0; j < n; j++) {
        C[array[j] - min]++; // зсув на min щоб перетвории значення елементів на індекси, які починаються з 0
    }
    int index = 0;
    for (int i = 0; i < range; i++) {
        while (C[i] > 0) {
            new_array[index] = i + min; //перетворити значеення елементів назад
            index++;
            C[i]--;
        }
    }

    delete[] C;
}

int binarySearch(int *array, int n, int number) {
    int left = 0;
    int right = n - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (array[mid] == number) {
            return mid;
        }else if (array[mid] < number) { // > спадання
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}
