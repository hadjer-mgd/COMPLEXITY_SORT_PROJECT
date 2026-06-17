#include <stdio.h>
#include <stdlib.h>
#include <math.h>  // for the pow function
#include <time.h>

// Key function that returns the digit at position i (0 = ones, 1 = tens, 2 = hundreds, etc.)
int key(int x, int i) {
    // Use division by 10^i to get the desired digit
    return (x / (int)pow(10, i)) % 10;
}

// Auxiliary sort function to reorder elements based on the digit at position i
void SortAux(int* A, int n, int i) {
    // Create a counting array for digits 0-9
    int count[10] = {0};
    int* output = (int*)malloc(n * sizeof(int));

    // Fill the counting array
    for (int j = 0; j < n; j++) {
        int digit = key(A[j], i);
        count[digit]++;
    }

    // Modify the counting array so it contains the ending index of each digit
    for (int j = 1; j < 10; j++) {
        count[j] += count[j - 1];
    }

    // Build the sorted output array
    for (int j = n - 1; j >= 0; j--) {
        int digit = key(A[j], i);
        count[digit]--;
        output[count[digit]] = A[j];
    }

    // Copy the sorted output back into the original array A
    for (int j = 0; j < n; j++) {
        A[j] = output[j];
    }

    // Free the dynamically allocated memory for output
    free(output);
}

// Radix sort function to sort the entire array based on each digit
void RadixSort(int* A, int n, int k) {
    // Iterate over the digit positions (from least significant to most significant)
    for (int i = 0; i < k; i++) {
        SortAux(A, n, i); // Apply the auxiliary sort for each digit position
    }
}

// Function to determine the number of digits in the largest number
int getMaxDigits(int* A, int n) {
    int max = A[0];
    for (int i = 1; i < n; i++) {
        if (A[i] > max) {
            max = A[i];
        }
    }

    // Count the number of digits in the maximum number
    int digits = 0;
    while (max > 0) {
        digits++;
        max /= 10;
    }
    return digits;
}

// Function to generate a random array of integers
void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000; // Generate random integers between 0 and 999
    }
}

int main() {

    clock_t start, end;

    int sizes[] = {1000, 5000, 10000, 50000, 100000, 500000, 1000000, 5000000, 10000000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);

    for (int i = 0; i < numSizes; i++)
    {

        printf("\nArray Size: %d\n", sizes[i]);

        int *A = malloc(sizes[i] * sizeof(int));

        generateRandomArray(A, sizes[i]);

        // The number of digits (k) in the largest number
        int k = getMaxDigits(A, sizes[i]);

        start = clock();
        // Apply the radix sort
        RadixSort(A, sizes[i], k);
        end = clock();
        double timeRadiaxSort = ((double)(end - start)) / CLOCKS_PER_SEC;

        printf("Radiax Sort Time: %f seconds\n", timeRadiaxSort);

        printf("\n");

    }
    return 0;
}
