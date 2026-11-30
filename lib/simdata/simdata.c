#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "simdata.h"

int *DataRange(int size, int min, int max) {
    static int semilla_lista = 0;

    if (size <= 0 || min > max) return NULL;

    int *array = malloc((size_t)size * sizeof(int));
    if (array == NULL) return NULL;

    /* Inicializar la semilla solo una vez, para que dos llamadas
       seguidas no generen los mismos números. */
    if (!semilla_lista) {
        srand((unsigned)time(NULL));
        semilla_lista = 1;
    }

    /* rand() puede dar pocos bits (RAND_MAX mínimo es 32767): se combinan
       dos llamadas para cubrir rangos grandes. */
    long long rango = (long long)max - min + 1;
    for (int i = 0; i < size; i++) {
        long long r = ((long long)rand() << 31) ^ rand();
        array[i] = (int)(min + r % rango);
    }
    return array;
}

int *Data(int size) {
    return DataRange(size, 1, 100);
}

int *CopyData(const int arr[], int size) {
    if (arr == NULL || size <= 0) return NULL;
    int *copia = malloc((size_t)size * sizeof(int));
    if (copia == NULL) return NULL;
    memcpy(copia, arr, (size_t)size * sizeof(int));
    return copia;
}

void PrintData(const int arr[], int size) {
    printf("[");
    for (int i = 0; i < size; i++) {
        printf("%d%s", arr[i], (i < size - 1) ? ", " : "");
    }
    printf("]\n");
}

int IsSorted(const int arr[], int size) {
    for (int i = 1; i < size; i++) {
        if (arr[i - 1] > arr[i]) return 0;
    }
    return 1;
}

void FreeData(int *arr) {
    free(arr);
}
