#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Fonction pour effectuer un swap de deux éléments
void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// --- GnomeSort ---
void gnomeSort(int arr[], int n) {
    int index = 0;
    while (index < n) {
        if (index == 0 || arr[index - 1] <= arr[index]) {
            index++;
        } else {
            swap(&arr[index - 1], &arr[index]);
            index--;
        }
    }
}

// Fonction pour générer un tableau trié
void generateSortedArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i + 1;  // Remplir avec des nombres triés
    }
}

// Fonction pour générer un tableau trié à l'envers
void generateReverseSortedArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;  // Remplir avec des nombres triés à l'envers
    }
}

int main() {
    srand(time(NULL)); // Initialiser le générateur de nombres aléatoires
    
    // Taille des tableaux pour les tests
    int sizes[] = {100, 500, 1000, 5000, 10000, 50000};
    int numSizes = sizeof(sizes) / sizeof(sizes[0]);
    
    for (int i = 0; i < numSizes; i++) {
        
        printf("\nArray Size: %d\n", sizes[i]);

        int *arr = (int *)malloc(sizes[i] * sizeof(int));


        // Test pour le meilleur cas (tableau trié)
        generateSortedArray(arr, sizes[i]);
        
        // Mesurer le temps d'exécution pour GnomeSort sur le meilleur cas
        clock_t startBest = clock();
        gnomeSort(arr, sizes[i]);
        clock_t endBest = clock();
        double gnomeTimeBest = ((double)(endBest - startBest)) / CLOCKS_PER_SEC;
        
        // Afficher les résultats du meilleur cas
        printf("Gnome Sort Time: %f seconds (best case)\n", gnomeTimeBest);
        


        // Test pour le pire cas (tableau trié à l'envers)
        generateReverseSortedArray(arr, sizes[i]);
        
        // Mesurer le temps d'exécution pour GnomeSort sur le pire cas
        clock_t startWorst = clock();
        gnomeSort(arr, sizes[i]);
        clock_t endWorst = clock();
        double gnomeTimeWorst = ((double)(endWorst - startWorst)) / CLOCKS_PER_SEC;
        
        // Afficher les résultats du pire cas
        printf("Gnome Sort Time: %f seconds (worst case)\n", gnomeTimeWorst);
        

        // Libérer la mémoire
        free(arr);
    }
    
    return 0;
}
