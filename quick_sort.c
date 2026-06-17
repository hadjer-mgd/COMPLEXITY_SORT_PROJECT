#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Fonction pour effectuer un swap de deux éléments
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// --- Partition ---
int partition(int arr[], int low, int high) {
    int pivot = arr[low];  // Choisir le pivot comme le premier élément
    int i = low - 1;
    int j = high + 1;
    
    while (1) {
        // Trouver un élément plus grand que le pivot
        do {
            i++;
        } while (arr[i] < pivot);
        
        // Trouver un élément plus petit que le pivot
        do {
            j--;
        } while (arr[j] > pivot);
        
        // Si les indices se croisent, retourner j
        if (i >= j) {
            return j;
        }
        
        // Échanger les éléments
        swap(&arr[i], &arr[j]);
    }
}

// --- QuickSort ---
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);  // Partitionner le tableau
        quickSort(arr, low, pi);  // Trier la sous-partie gauche
        quickSort(arr, pi + 1, high);  // Trier la sous-partie droite
    }
}

// Fonction pour générer un tableau aléatoire
void generateRandomArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000;  // Remplir avec des nombres aléatoires
    }
}

// Fonction pour afficher un tableau
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL)); // Initialiser le générateur de nombres aléatoires
    
    // Taille des tableaux pour les tests
    int sizes[] = {5000, 10000, 50000, 100000, 500000, 1000000, 5000000, 10000000, 50000000, 100000000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);
    
    for (int i = 0; i < numSizes; i++) {

        printf("\nArray Size: %d\n", sizes[i]);
        
        // Générer un tableau aléatoire pour QuickSort
        int *arr = (int *)malloc(sizes[i] * sizeof(int));
        generateRandomArray(arr, sizes[i]);

        // Mesurer le temps d'exécution pour QuickSort
        clock_t start = clock();
        quickSort(arr, 0, sizes[i] - 1);
        clock_t end = clock();
        double quickTime = ((double)(end - start)) / CLOCKS_PER_SEC;
        
        
        printf("Quick Sort Time: %f seconds\n\n", quickTime);
        
        // Libérer la mémoire
        free(arr);
    }
    
    return 0;
}
