#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/**
 * Subrutina de Counting Sort estable basada en el dígito (exp).
 */
static void counting_sort_por_digito(int* arr, int n, int exp) {
    int* salida = (int*)malloc(n * sizeof(int));
    if (!salida) return;

    int conteo[10] = {0};

    // Contar la frecuencia de cada dígito en la posición actual
    for (int i = 0; i < n; i++) {
        int digito = (arr[i] / exp) % 10;
        conteo[digito]++;
    }

    // Calcular posiciones acumuladas
    for (int i = 1; i < 10; i++) {
        conteo[i] += conteo[i - 1];
    }

    // Construir el arreglo de salida en orden inverso para garantizar estabilidad
    for (int i = n - 1; i >= 0; i--) {
        int digito = (arr[i] / exp) % 10;
        salida[conteo[digito] - 1] = arr[i];
        conteo[digito]--;
    }

    // Copiar de regreso al arreglo original
    for (int i = 0; i < n; i++) {
        arr[i] = salida[i];
    }

    free(salida);
}

/**
 * Ordena un arreglo de enteros positivos con Radix Sort (LSD).
 */
static void radix_sort_positivos(int* arr, int n) {
    if (n <= 1) return;

    // Encontrar el valor máximo para determinar la cantidad de dígitos
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) max = arr[i];
    }

    // Aplicar Counting Sort para cada dígito: unidades (1), decenas (10), etc.
    for (int exp = 1; max / exp > 0; exp *= 10) {
        counting_sort_por_digito(arr, n, exp);
    }
}

/**
 * Radix Sort completo para enteros (soporta positivos, cero y negativos).
 * 
 * @param arr Puntero al arreglo de enteros.
 * @param n   Número de elementos.
 * @return    Puntero al arreglo ordenado.
 */
int* radix_sort(int* arr, int n) {
    if (arr == NULL || n <= 1) {
        return arr;
    }

    // Separar negativos y no negativos
    int cont_neg = 0, cont_pos = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] < 0) cont_neg++;
        else cont_pos++;
    }

    // Si solo hay no negativos, ordenar directamente
    if (cont_neg == 0) {
        radix_sort_positivos(arr, n);
        return arr;
    }

    int* negativos = (int*)malloc(cont_neg * sizeof(int));
    int* positivos = (int*)malloc(cont_pos * sizeof(int));
    if (!negativos || !positivos) {
        free(negativos);
        free(positivos);
        return arr;
    }

    int idx_neg = 0, idx_pos = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] < 0) {
            negativos[idx_neg++] = -arr[i]; // Convertir a positivo para ordenarlo
        } else {
            positivos[idx_pos++] = arr[i];
        }
    }

    // Ordenar ambas partes
    radix_sort_positivos(negativos, cont_neg);
    radix_sort_positivos(positivos, cont_pos);

    // Los negativos se vuelven a invertir al ponerles signo negativo
    int k = 0;
    for (int i = cont_neg - 1; i >= 0; i--) {
        arr[k++] = -negativos[i];
    }
    for (int i = 0; i < cont_pos; i++) {
        arr[k++] = positivos[i];
    }

    free(negativos);
    free(positivos);
    return arr;
}

int main(void) {
    int n = 100000;
    int* datos = (int*)malloc(n * sizeof(int));
    if (!datos) return 1;

    srand((unsigned int)time(NULL));
    for (int i = 0; i < n; i++) {
        // Genera valores entre -50000 y 50000
        datos[i] = (rand() % 100001) - 50000;
    }

    // --- Medición de tiempo ---
    clock_t inicio = clock();

    datos = radix_sort(datos, n);

    clock_t fin = clock();
    // --------------------------

    double segundos = (double)(fin - inicio) / CLOCKS_PER_SEC;
    double milisegundos = segundos * 1000.0;

    printf("Radix Sort finalizado:\n");
    printf("- Elementos: %d\n", n);
    printf("- Tiempo: %.6f segundos (%.3f ms)\n\n", segundos, milisegundos);

    // Validar orden ascendente
    int orden_correcto = 1;
    for (int i = 0; i < n - 1; i++) {
        if (datos[i] > datos[i + 1]) {
            orden_correcto = 0;
            break;
        }
    }
    printf("Verificacion de orden: %s\n", orden_correcto ? "CORRECTO" : "FALLO");

    free(datos);
    return 0;
}