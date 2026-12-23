#ifndef SORTING_H
#define SORTING_H

void bubbleSort(int* array, int n);
void insertionSort(int* array, int n);

void merge(int* array, int left, int mid, int right);
void mergeSort(int* array, int left, int right);

void heapify(int* array, int n, int i);
void buildHeap(int* array, int n);
void heapSort(int* array, int n);

int partition(int* array, int start, int end);
void quickSort(int* array, int start, int end);

void countingSort(int* array, int* new_array, int n);

int binarySearch(int* array, int n, int number);

#endif
