#ifndef MORD_H
#define MORD_H

/*
 * Métodos de ordenamiento (orden ascendente).
 * Todos ordenan el arreglo "en el lugar" (modifican arr) y
 * regresan el mismo puntero para poder encadenar llamadas.
 *   arr : arreglo de enteros
 *   n   : número de elementos
 * RadixSort regresa NULL si no hay memoria para su arreglo auxiliar.
 */

int *Burbuja(int arr[], int n);
int *Insercion(int arr[], int n);
int *Seleccion(int arr[], int n);
int *QuickSort(int arr[], int n);
int *ShellSort(int arr[], int n);
int *RadixSort(int arr[], int n);
int *Sort(int arr[], int n);   /* usa qsort() de la librería estándar */

#endif
