// Implementation of Bubble Sort and Optimized Bubble Sort in C
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Function to swap two integers
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Standard Bubble Sort implementation
void bubbleSort(int arr[], int n) {
    bool change = true;
    while (change==true){
        change = false; 
        for (int i = 0; i < n - 1; i++) {
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                change = true;  // si aucun échange n'est effectué (tableau est trié) la boucle s'arrête.
            }
        }
    } 
}

// Optimized Bubble Sort implementation
void bubbleSortOptimized(int arr[], int n) {
    int m = n - 1;
    bool change = true;
    while (change==true){
        change = false;
        for (int i = 0; i < m; i++) { // reduit m (les elements qui sont tree)
            if (arr[i] > arr[i + 1]) {
                swap(&arr[i], &arr[i + 1]);
                change = true;
            }
        }
        m--; // Reduce the range of comparison
    } 
}

// Function to generate a random array of integers
void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000; // Generate random integers between 0 and 999
    }
}

// Function to generate a sorted array of integers
void generateSortedArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i; 
    }
}

// Function to measure and compare the performance of the two algorithms in worst case
void compareBubbleSortsWorst(int n) {
    int *arr1 = malloc(n * sizeof(int));
    int *arr2 = malloc(n * sizeof(int));

    clock_t start, end;

    generateRandomArray(arr1, n); // un tableau non tree
    for (int i = 0; i < n; i++) {
        arr2[i] = arr1[i];
    }
    
    // Measure time for standard Bubble Sort
    start = clock();
    bubbleSort(arr1, n);
    end = clock();
    double timeBubbleSort1 = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Measure time for Optimized Bubble Sort
    start = clock();
    bubbleSortOptimized(arr2, n);
    end = clock();
    double timeBubbleSortOptimized1 = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Standard Bubble Sort Time: %f seconds\n", timeBubbleSort1);
    printf("Optimized Bubble Sort Time: %f seconds\n", timeBubbleSortOptimized1);

    free(arr1);
    free(arr2);
}

// Function to measure and compare the performance of the two algorithms in best case
void compareBubbleSortsBest(int n) {
    int *arr1 = malloc(n * sizeof(int));
    int *arr2 = malloc(n * sizeof(int));

    clock_t start, end;

    generateSortedArray(arr1, n); // c ca le difference entre le best case et le worst case
    for (int i = 0; i < n; i++) {
        arr2[i] = arr1[i];
    }

    // Measure time for standard Bubble Sort
    start = clock();
    bubbleSort(arr1, n);
    end = clock();
    double timeBubbleSort2 = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Measure time for Optimized Bubble Sort
    start = clock();
    bubbleSortOptimized(arr2, n);
    end = clock();
    double timeBubbleSortOptimized2 = ((double)(end - start)) / CLOCKS_PER_SEC;

    printf("Standard Bubble Sort Time: %f seconds\n", timeBubbleSort2);
    printf("Optimized Bubble Sort Time: %f seconds\n", timeBubbleSortOptimized2);

    free(arr1);
    free(arr2);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Test with different array sizes
    int sizes[] = {500, 1000, 4000, 7000, 10000, 40000, 70000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int i = 0; i < numSizes; i++) {
        
        printf("\nArray Size: %d\n", sizes[i]);

        printf("------------------- Worst Case -----------------------\n");

        compareBubbleSortsWorst(sizes[i]);

        printf("------------------- Best Case -----------------------\n");

        compareBubbleSortsBest(sizes[i]);

    }

    return 0;
}
