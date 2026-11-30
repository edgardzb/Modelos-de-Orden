/*
 * mo.c - Menú principal de Métodos de Ordenamiento.
 * Ordena una colección de enteros de forma simultánea (un hilo por método)
 * con Burbuja, QuickSort, ShellSort y RadixSort.
 *
 * Compilar:  gcc -O2 -Wall -pthread -Ilib/mord -Ilib/simdata -Ilib/hilos \
 *              mo.c lib/mord/mord.c lib/simdata/simdata.c lib/hilos/hilos.c -o mo
 * Ejecutar:  ./mo
 */
#include <stdio.h>

#include "hilos.h"
#include "simdata.h"

#define RESET   "\033[0m"
#define ROJO    "\033[31m"
#define VERDE   "\033[32m"
#define AMARILLO "\033[33m"
#define AZUL    "\033[34m"
#define MAGENTA "\033[35m"
#define CIAN    "\033[36m"
#define BLANCO  "\033[37m"

static void begin(void) {
    printf("╔══════════════════════════════════════════════════════════════════════════╗\n");
    printf("║                       Métodos de Ordenamiento en C                       ║\n");
    printf("╠══════════════════════════════════════════════════════════════════════════╣\n");
    printf("║                                                                          ║\n");
    printf("║                    ..▄███▄███▄                                           ║\n");
    printf("║                    ..█████████                                           ║\n");
    printf("║                    ..::▀█████▀.                                          ║\n");
    printf("║                    ..:..▀█▀                                              ║\n");
    printf("║                    ..:..█.                                               ║\n");
    printf("║                    ..:.█                                                 ║\n");
    printf("║                    ...█                                                  ║\n");
    printf("║                    ..█....███████                                        ║\n");
    printf("║                    .██...██##███#██:                                     ║\n");
    printf("║                    ██...█######█#████                                    ║\n");
    printf("║                    ██..██###(o)##█#█#█                                   ║\n");
    printf("║                    ███###█#####█#█####█                                  ║\n");
    printf("║                    ▀██##█.██####██#####█                                 ║\n");
    printf("║                    .▀██▀..█#############█                                ║\n");
    printf("║                    ....:...█#####█######█                                ║\n");
    printf("║                    ....:...█####█#█#####█                                ║\n");
    printf("║                    .:..:...█###█###█####█                                ║\n");
    printf("║                    .:..:...█###█...█###█                                 ║\n");
    printf("║                    .:..:..██#██...██##██                                 ║\n");
    printf("║                    █████████████████████                                 ║\n");
    printf("║                                                                          ║\n");
    printf("║   ___          _                                 _        _              ║\n");
    printf("║  / _ \\ _ _  __| |___ _ _  __ _ _ __  _  ___ _ _ | |_ ___ | |             ║\n");
    printf("║ | (_) | '_|/ _` / -_) ' \\/ _` | '  \\| || -_) ' \\|  _/ _ \\|_|             ║\n");
    printf("║  \\___/|_|  \\__,_\\___|_||_\\__,_|_|_|_|\\_,_\\___|_||_|\\__\\___/(_)             ║\n");
    printf("║                                                                          ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════════╝\n");
}

static void menu(void) {
    printf("\n"CIAN"══════════════════ MENÚ ══════════════════"RESET"\n");
    printf(AMARILLO"  1)"RESET" Ordenar enteros aleatorios\n");
    printf(AMARILLO"  2)"RESET" Capturar los enteros manualmente\n");
    printf(AMARILLO"  3)"RESET" Salir\n");
    printf(CIAN"══════════════════════════════════════════"RESET"\n");
}

int main(void) {
    begin();

    while (1) {
        int opcion, num;
        menu();
        if (!LeerEntero(BLANCO"Elige una opción: "RESET, &opcion)) {
            if (feof(stdin)) break;
            printf(ROJO"Opción inválida."RESET"\n");
            continue;
        }
        if (opcion == 3) break;
        if (opcion != 1 && opcion != 2) {
            printf(ROJO"Opción inválida."RESET"\n");
            continue;
        }

        if (!LeerEntero(BLANCO"Escribe el Número de Elementos que deseas ordenar: "RESET, &num)
            || num <= 0) {
            if (feof(stdin)) break;
            printf(ROJO"El número de elementos debe ser un entero mayor que 0."RESET"\n");
            continue;
        }

        int *datos = NULL;
        if (opcion == 1) {
            int minimo, maximo;
            if (!LeerEntero(BLANCO"Valor mínimo: "RESET, &minimo) ||
                !LeerEntero(BLANCO"Valor máximo: "RESET, &maximo) || minimo > maximo) {
                if (feof(stdin)) break;
                printf(ROJO"Rango inválido (el mínimo debe ser <= al máximo)."RESET"\n");
                continue;
            }
            datos = DataRange(num, minimo, maximo);
        } else {
            datos = CapturarDatos(num);
            if (!datos && feof(stdin)) break;
        }

        if (!datos) {
            printf(ROJO"No hay memoria para %d elementos."RESET"\n", num);
            continue;
        }

        int ok = OrdenarSimultaneo(datos, num);
        printf("%s\n", ok ? VERDE"Todos los métodos ordenaron correctamente."RESET
                           : ROJO"Algún método falló."RESET);
        FreeData(datos);
    }

    printf(MAGENTA"\n¡Hasta luego!"RESET"\n");
    return 0;
}
