/*
 * pruebaHilos.c
 * Prueba rápida, sin menú: ordena N enteros aleatorios de forma simultánea
 * con Burbuja, QuickSort, ShellSort y RadixSort (ver lib/hilos).
 * Para el programa con menú, usa mo.c.
 *
 * Compilar:  gcc -O2 -Wall -pthread -Ilib/mord -Ilib/simdata -Ilib/hilos \
 *              pruebaHilos.c lib/mord/mord.c lib/simdata/simdata.c lib/hilos/hilos.c -o pruebaHilos
 * Ejecutar:  ./pruebaHilos           (20000 enteros)
 *            ./pruebaHilos 50000     (50000 enteros)
 */
#include <stdio.h>
#include <stdlib.h>

#include "hilos.h"
#include "simdata.h"

int main(int argc, char **argv) {
    int n = (argc > 1) ? atoi(argv[1]) : 20000;
    if (n <= 0) {
        fprintf(stderr, "Uso: %s [numero_de_elementos > 0]\n", argv[0]);
        return 1;
    }

    int *base = DataRange(n, -1000000, 1000000);
    if (!base) {
        fprintf(stderr, "Sin memoria para %d elementos.\n", n);
        return 1;
    }

    int ok = OrdenarSimultaneo(base, n);
    FreeData(base);
    return ok ? 0 : 1;
}
