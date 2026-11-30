#ifndef SIMDATA_H
#define SIMDATA_H

/* Crea un arreglo de "size" enteros aleatorios entre 1 y 100.
   Regresa NULL si size <= 0 o si no hay memoria. Liberar con FreeData(). */
int *Data(int size);

/* Igual que Data(), pero con valores entre min y max (incluidos).
   Regresa NULL si size <= 0, min > max o no hay memoria. */
int *DataRange(int size, int min, int max);

/* Crea una copia del arreglo (útil para ordenar los mismos datos
   con cada método). Liberar con FreeData(). */
int *CopyData(const int arr[], int size);

/* Imprime el arreglo en una línea: [a, b, c, ...] */
void PrintData(const int arr[], int size);

/* Regresa 1 si el arreglo está en orden ascendente, 0 si no. */
int IsSorted(const int arr[], int size);

/* Libera la memoria de un arreglo creado con Data() o CopyData(). */
void FreeData(int *arr);

#endif
