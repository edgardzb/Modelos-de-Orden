# mord.h Librería de Métodos de Ordenamiento

#### Creado por Alumnos de la materia de Estructura de Datos

Esta librería contiene funciones para los siguientes métodos de ordenamiento:

* Burbuja
* Inserción
* Selección
* QuickSort
* ShellSort
* RadixSort
* Sort

Todas ordenan de menor a mayor, modifican el arreglo que reciben ("en el lugar") y regresan el mismo puntero.

### 1. Cómo usar la librería

Incluye el encabezado en tu programa y llama al método con el arreglo y su número de elementos:

~~~c
#include <stdio.h>
#include "mord.h"

int main(void) {
    int datos[] = {5, -3, 99, 0, 7};
    int n = 5;

    QuickSort(datos, n);

    for (int i = 0; i < n; i++)
        printf("%d ", datos[i]);   /* -3 0 5 7 99 */
    printf("\n");
    return 0;
}
~~~

Al compilar hay que agregar `mord.c` y la carpeta del encabezado:

~~~sh
gcc -Wall -Ilib/mord ejemplo.c lib/mord/mord.c -o ejemplo
~~~

### 2. Funciones de `mord.h`

| Función | Método | Complejidad (caso promedio) |
|---|---|---|
| `int *Burbuja(int arr[], int n)` | Burbuja, con corte si ya no hubo intercambios | O(n²) |
| `int *Insercion(int arr[], int n)` | Inserción | O(n²) |
| `int *Seleccion(int arr[], int n)` | Selección | O(n²) |
| `int *QuickSort(int arr[], int n)` | QuickSort con partición de Hoare y pivote central | O(n log n) |
| `int *ShellSort(int arr[], int n)` | ShellSort con saltos de Knuth (1, 4, 13, 40, …) | ≈ O(n^1.5) |
| `int *RadixSort(int arr[], int n)` | Radix LSD en base 256; acepta negativos | O(n) |
| `int *Sort(int arr[], int n)` | `qsort()` de la librería estándar | O(n log n) |

`RadixSort` necesita un arreglo auxiliar del mismo tamaño. Si no hay memoria para él, regresa `NULL` y deja el arreglo sin cambios.

### 3. Librería de datos: `simdata.h`

Funciones de apoyo para crear y revisar arreglos de prueba:

| Función | Qué hace |
|---|---|
| `int *Data(int size)` | Crea `size` enteros aleatorios entre 1 y 100 |
| `int *DataRange(int size, int min, int max)` | Crea `size` enteros aleatorios entre `min` y `max` (incluidos) |
| `int *CopyData(const int arr[], int size)` | Crea una copia del arreglo, para ordenar los mismos datos con varios métodos |
| `void PrintData(const int arr[], int size)` | Imprime el arreglo como `[a, b, c]` |
| `int IsSorted(const int arr[], int size)` | Regresa 1 si está ordenado de menor a mayor, 0 si no |
| `void FreeData(int *arr)` | Libera un arreglo creado con `Data`, `DataRange` o `CopyData` |

`Data`, `DataRange` y `CopyData` regresan `NULL` si el tamaño no es válido o no hay memoria.

Ejemplo comparando dos métodos con los mismos datos:

~~~c
#include <stdio.h>
#include "mord.h"
#include "simdata.h"

int main(void) {
    int n = 10;
    int *a = DataRange(n, -50, 50);
    int *b = CopyData(a, n);

    PrintData(a, n);
    Burbuja(a, n);
    RadixSort(b, n);
    PrintData(a, n);
    printf("Burbuja: %s, Radix: %s\n",
           IsSorted(a, n) ? "ordenado" : "error",
           IsSorted(b, n) ? "ordenado" : "error");

    FreeData(a);
    FreeData(b);
    return 0;
}
~~~

~~~sh
gcc -Wall -Ilib/mord -Ilib/simdata ejemplo.c lib/mord/mord.c lib/simdata/simdata.c -o ejemplo
~~~

### 4. Ordenamiento simultáneo con hilos: `hilos.h`

Ordena la misma colección de enteros con **Burbuja, QuickSort, ShellSort y RadixSort al mismo tiempo**, un hilo (`pthread`) por método:

| Función | Qué hace |
|---|---|
| `int OrdenarSimultaneo(const int base[], int n)` | Ordena copias de `base` con los 4 métodos a la vez, imprime el tiempo de cada uno y verifica el resultado. Regresa 1 si todos ordenaron bien |
| `int LeerEntero(const char *msg, int *valor)` | Muestra `msg` y lee un entero. Regresa 0 si lo escrito no era un entero |
| `int *CapturarDatos(int n)` | Pide al usuario `n` enteros uno por uno |

Cómo funciona:

1. Cada hilo recibe **su propia copia** de los datos, así ningún hilo modifica los datos de otro.
2. Los 4 hilos se crean y esperan una señal (mutex con variable de condición) para **arrancar al mismo tiempo**.
3. Cada hilo mide su propio tiempo y avisa cuando termina, protegido con un mutex para que los mensajes no se mezclen.
4. Al final se verifica que cada arreglo esté ordenado y que los 4 resultados sean idénticos.

### 5. Programa principal: `mo.c`

Muestra el título y un menú:

1. **Ordenar enteros aleatorios**: pide la cantidad de elementos, el valor mínimo y el máximo.
2. **Capturar los enteros manualmente**: pide la cantidad y luego cada dato.
3. **Salir.**

Compilar y ejecutar:

~~~sh
gcc -O2 -Wall -pthread -Ilib/mord -Ilib/simdata -Ilib/hilos \
    mo.c lib/mord/mord.c lib/simdata/simdata.c lib/hilos/hilos.c -o mo
./mo
~~~

Ejemplo de resultado con 50,000 enteros aleatorios:

~~~text
Iniciando 4 hilos simultáneos para N = 50000 elementos...
  -> 1. RadixSort    terminó en 0.000753 s
  -> 2. QuickSort    terminó en 0.002156 s
  -> 3. ShellSort    terminó en 0.002879 s
  -> 4. Burbuja      terminó en 0.540430 s

Método       |     Tiempo (s) |  Tiempo (ms) | Verificación
-------------+----------------+--------------+-------------
Burbuja      |       0.540430 |      540.430 | CORRECTO
QuickSort    |       0.002156 |        2.156 | CORRECTO
ShellSort    |       0.002879 |        2.879 | CORRECTO
RadixSort    |       0.000753 |        0.753 | CORRECTO

Los 4 métodos dieron el mismo resultado: SÍ
Tiempo total de la ejecución paralela (pared): 0.540482 s
~~~

Si hay 20 elementos o menos, también se imprimen los datos originales y los ordenados.

Para una prueba rápida sin menú está `pruebaHilos.c`. Se compila igual, cambiando `mo.c` por `pruebaHilos.c` y `-o mo` por `-o pruebaHilos`. Se ejecuta con `./pruebaHilos 50000`.

> **Nota:** Burbuja es O(n²). Con 100,000 elementos tarda unos segundos, pero con varios cientos de miles puede tardar minutos. El programa avisa a partir de 300,000 elementos.

### 6. Estructura de archivos

~~~text
Modelos de Orden/
├── mo.c                 Programa principal con menú
├── pruebaHilos.c        Prueba rápida sin menú
├── README.md            Este documento
├── Manual.md            Manual tal como quedó en clase
└── lib/
    ├── mord/            Métodos de ordenamiento (mord.h, mord.c)
    ├── simdata/         Generación y revisión de datos (simdata.h, simdata.c)
    └── hilos/           Ordenamiento simultáneo con hilos (hilos.h, hilos.c)
~~~
