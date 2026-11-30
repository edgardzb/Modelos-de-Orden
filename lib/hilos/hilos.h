#ifndef HILOS_H
#define HILOS_H

/*
 * Ordenamiento simultáneo con hilos (pthreads).
 * Usa los métodos de lib/mord: Burbuja, QuickSort, ShellSort y RadixSort.
 */

/* Ordena copias de "base" con los 4 métodos al mismo tiempo (un hilo por
   método), imprime los tiempos y la verificación.
   "base" no se modifica. Regresa 1 si todos ordenaron bien, 0 si no. */
int OrdenarSimultaneo(const int base[], int n);

/* Lee un entero de la entrada mostrando "msg". Regresa 1 si se leyó,
   0 si lo escrito no era un entero (y descarta esa línea). */
int LeerEntero(const char *msg, int *valor);

/* Pide al usuario "n" enteros uno por uno. Liberar con FreeData().
   Regresa NULL si n <= 0 o no hay memoria. */
int *CapturarDatos(int n);

#endif
