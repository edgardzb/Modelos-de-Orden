#include <stdio.h>
#include <stdlib.h>
#include "mord.h"

static void intercambiar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

/* ---------- Burbuja ---------- */
int *Burbuja(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int hubo_cambio = 0;
        for (int j = 0; j < n - 1 - i; j++) {
            if (arr[j] > arr[j + 1]) {
                intercambiar(&arr[j], &arr[j + 1]);
                hubo_cambio = 1;
            }
        }
        if (!hubo_cambio) break;   /* ya está ordenado */
    }
    return arr;
}

/* ---------- Inserción ---------- */
int *Insercion(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int clave = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > clave) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = clave;
    }
    return arr;
}

/* ---------- Selección ---------- */
int *Seleccion(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int pos_menor = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[pos_menor]) {
                pos_menor = j;
            }
        }
        if (pos_menor != i) {
            intercambiar(&arr[i], &arr[pos_menor]);
        }
    }
    return arr;
}

/* ---------- QuickSort ---------- */
/* Partición de Hoare con pivote central: se comporta bien con muchos
   valores repetidos. La recursión va sobre la parte pequeña y el bucle
   sobre la grande, así la pila queda en O(log n) (importante en hilos). */
static void quick_rec(int arr[], int bajo, int alto) {
    while (bajo < alto) {
        int pivote = arr[bajo + (alto - bajo) / 2];
        int i = bajo - 1;
        int j = alto + 1;
        while (1) {
            do { i++; } while (arr[i] < pivote);
            do { j--; } while (arr[j] > pivote);
            if (i >= j) break;
            intercambiar(&arr[i], &arr[j]);
        }
        if (j - bajo < alto - j) {
            quick_rec(arr, bajo, j);
            bajo = j + 1;
        } else {
            quick_rec(arr, j + 1, alto);
            alto = j;
        }
    }
}

int *QuickSort(int arr[], int n) {
    if (arr && n > 1) quick_rec(arr, 0, n - 1);
    return arr;
}

/* ---------- ShellSort ---------- */
/* Saltos de Knuth: 1, 4, 13, 40, 121, ... */
int *ShellSort(int arr[], int n) {
    int salto = 1;
    while (salto < n / 3) salto = 3 * salto + 1;
    for (; salto > 0; salto /= 3) {
        for (int i = salto; i < n; i++) {
            int temp = arr[i];
            int j = i;
            while (j >= salto && arr[j - salto] > temp) {
                arr[j] = arr[j - salto];
                j -= salto;
            }
            arr[j] = temp;
        }
    }
    return arr;
}

/* ---------- RadixSort ---------- */
/* LSD en base 256: 4 pasadas de un byte. Admite negativos: en el byte
   más significativo, 128..255 (bit de signo encendido) van primero. */
int *RadixSort(int arr[], int n) {
    if (!arr || n <= 1) return arr;
    unsigned int *temp = malloc((size_t)n * sizeof *temp);
    if (!temp) return NULL;   /* sin memoria: arr queda sin cambios */

    unsigned int *src = (unsigned int *)arr;
    unsigned int *dst = temp;

    for (int byte = 0; byte < 4; byte++) {
        int conteo[256] = {0};
        int shift = byte * 8;

        for (int i = 0; i < n; i++)
            conteo[(src[i] >> shift) & 0xFF]++;

        int offset = 0;
        int inicio = (byte == 3) ? 128 : 0;
        for (int k = 0; k < 256; k++) {
            int b = (inicio + k) & 0xFF;
            int c = conteo[b];
            conteo[b] = offset;
            offset += c;
        }

        for (int i = 0; i < n; i++)
            dst[conteo[(src[i] >> shift) & 0xFF]++] = src[i];

        unsigned int *sw = src; src = dst; dst = sw;
    }

    /* 4 pasadas (número par): el resultado ya quedó en arr. */
    free(temp);
    return arr;
}

/* ---------- Sort (qsort de stdlib) ---------- */
static int comparar(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int *Sort(int arr[], int n) {
    if (n > 1) qsort(arr, (size_t)n, sizeof(int), comparar);
    return arr;
}
