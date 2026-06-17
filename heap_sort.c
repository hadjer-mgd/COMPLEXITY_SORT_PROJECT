#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Fonction pour permuter deux éléments
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Fonction pour "heapifier" un sous-arbre en tant que min-heap
void heapify(int arr[], int n, int i) {
    int smallest = i;        // On suppose que la racine est le plus petit
    int left = 2 * i + 1;    // Enfant gauche
    int right = 2 * i + 2;   // Enfant droit

    // Vérifier si l'enfant gauche est plus petit que la racine
    if (left < n && arr[left] < arr[smallest])
        smallest = left;

    // Vérifier si l'enfant droit est plus petit que la racine actuelle
    if (right < n && arr[right] < arr[smallest])
        smallest = right;

    // Si la racine n'est pas le plus petit, échange et continue
    if (smallest != i) {
        swap(&arr[i], &arr[smallest]);
        heapify(arr, n, smallest); // si la propriété est encore violée.
    }
}

// Fonction pour construire un min-heap
void buildHeap(int arr[], int n) {
    // On commence par les nœuds non-feuilles et on remonte vers la racine
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i); //pour corriger la structure
    }
}

// Fonction pour supprimer le minimum du min-heap
int delete_Min(int arr[], int *n) {
    if (*n <= 0) return -1; // Si le tas est vide, retourner une valeur invalide

    int min = arr[0];       // Le minimum est la racine
    arr[0] = arr[*n - 1];   // Remplacer la racine par le dernier élément
    (*n)--;                 // Réduire la taille du tas

    // Réappliquer heapify pour restaurer la propriété du min-heap
    heapify(arr, *n, 0);

    return min;
}

// Fonction principale pour trier un tableau en ordre croissant
void heapSort(int arr[], int n, int sorted[]) {
    // Étape 1 : Construire un min-heap
    buildHeap(arr, n);

    // Étape 2 : Extraire chaque minimum et le stocker dans le tableau trié
    int size = n; // Taille actuelle du tas
    for (int i = 0; i < n; i++) {
        sorted[i] = delete_Min(arr, &size);
    }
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

    for (int i = 0; i < numSizes; i++){
        
        printf("\nArray Size: %d\n", sizes[i]);

        int *arr = malloc(sizes[i] * sizeof(int));
        int *sorted  = malloc(sizes[i] * sizeof(int)); // Tableau auxiliaire pour stocker le résultat trié

        generateRandomArray(arr, sizes[i]);

        start = clock();
        // Trier le tableau
        heapSort(arr, sizes[i], sorted);
        end = clock();
        
        double timeHeapSort = ((double)(end - start)) / CLOCKS_PER_SEC;

        printf("Heap Sort Time: %f seconds\n", timeHeapSort);

        printf("\n");

        free(arr);
        free(sorted);

    }

    return 0;
}
