#include <stdio.h>
#include "lib/simdata/simdata.h"
#include <time.h>

int* shell_sort(int* arr, int n) {
    if (arr == NULL || n <= 1) {
        return arr;
    }

    // Comienza con una brecha (gap) grande y la reduce a la mitad en cada iteración
    for (int gap = n / 2; gap > 0; gap /= 2) {
        // Realiza un ordenamiento por inserción para el tamaño de brecha actual
        for (int i = gap; i < n; i++) {
            int temp = arr[i];
            int j;

            // Desplaza los elementos que son mayores que temp hacia adelante
            for (j = i; j >= gap && arr[j - gap] > temp; j -= gap) {
                arr[j] = arr[j - gap];
            }

            // Coloca el valor en su posición correspondiente
            arr[j] = temp;
        }
    }

    return arr;
}

int main() {
    int n = 10000000000;
    int *arr = Data(n); // arreglo de n enteros aleatorios (1..100)
    if (arr == NULL) {
        fprintf(stderr, "No se pudo crear el arreglo\n");
        return 1;
    }

    clock_t start = clock();
    shell_sort(arr, n);
    clock_t end = clock();

    double time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Time taken by Shell Sort: %f seconds\n", time_taken);
    printf("Ordenado: %s\n", IsSorted(arr, n) ? "si" : "no");

    FreeData(arr);

    return 0;
}