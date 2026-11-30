#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <pthread.h>

#include "hilos.h"
#include "mord.h"
#include "simdata.h"

#define NUM_HILOS      4
#define MAX_MOSTRAR    20        /* si n <= esto, se imprimen los arreglos */
#define AVISO_BURBUJA  300000    /* Burbuja es O(n^2): avisar si n es grande */

typedef int *(*FuncOrden)(int arr[], int n);

/* --- Parámetros y métricas de cada hilo --- */
typedef struct {
    const char *nombre;
    FuncOrden   ordenar;
    int        *arreglo;
    int         n;
    double      tiempo_segundos;
    int         fallo;           /* 1 si el método regresó NULL */
} TareaOrdenamiento;

/* --- Señal de arranque: todos los hilos empiezan a la vez --- */
static pthread_mutex_t mutex_inicio = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t  cond_inicio  = PTHREAD_COND_INITIALIZER;
static int             arrancar     = 0;

/* --- Orden de terminación --- */
static pthread_mutex_t mutex_fin = PTHREAD_MUTEX_INITIALIZER;
static int             lugar_fin = 0;

static double get_time_seconds(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

static void limpiar_entrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int LeerEntero(const char *msg, int *valor) {
    printf("%s", msg);
    fflush(stdout);
    int r = scanf("%d", valor);
    if (r == EOF) { *valor = 0; return 0; }
    if (r != 1) { limpiar_entrada(); return 0; }
    return 1;
}

int *CapturarDatos(int n) {
    if (n <= 0) return NULL;
    int *datos = malloc((size_t)n * sizeof *datos);
    if (!datos) return NULL;
    for (int i = 0; i < n; i++) {
        char msg[32];
        snprintf(msg, sizeof msg, "  dato[%d]: ", i);
        while (!LeerEntero(msg, &datos[i])) {
            if (feof(stdin)) { free(datos); return NULL; }
            printf("  Valor inválido, escribe un entero.\n");
        }
    }
    return datos;
}

/* Rutina de cada hilo (una sola, genérica) */
static void *worker(void *arg) {
    TareaOrdenamiento *t = arg;

    pthread_mutex_lock(&mutex_inicio);
    while (!arrancar)
        pthread_cond_wait(&cond_inicio, &mutex_inicio);
    pthread_mutex_unlock(&mutex_inicio);

    double t0 = get_time_seconds();
    t->fallo = (t->ordenar(t->arreglo, t->n) == NULL);
    t->tiempo_segundos = get_time_seconds() - t0;

    pthread_mutex_lock(&mutex_fin);
    int lugar = ++lugar_fin;
    printf("  -> %d. %-12s terminó en %.6f s\n", lugar, t->nombre, t->tiempo_segundos);
    fflush(stdout);
    pthread_mutex_unlock(&mutex_fin);

    return NULL;
}

int OrdenarSimultaneo(const int base[], int n) {
    if (!base || n <= 0) return 0;

    if (n >= AVISO_BURBUJA)
        printf("\nAviso: Burbuja es O(n^2); con %d elementos puede tardar bastante.\n", n);

    TareaOrdenamiento tareas[NUM_HILOS] = {
        { "Burbuja",   Burbuja,   NULL, n, 0.0, 0 },
        { "QuickSort", QuickSort, NULL, n, 0.0, 0 },
        { "ShellSort", ShellSort, NULL, n, 0.0, 0 },
        { "RadixSort", RadixSort, NULL, n, 0.0, 0 },
    };

    /* Cada hilo trabaja con su propia copia (sin condiciones de carrera) */
    for (int i = 0; i < NUM_HILOS; i++) {
        tareas[i].arreglo = CopyData(base, n);
        if (!tareas[i].arreglo) {
            fprintf(stderr, "Sin memoria para la copia de %s.\n", tareas[i].nombre);
            for (int k = 0; k < i; k++) FreeData(tareas[k].arreglo);
            return 0;
        }
    }

    if (n <= MAX_MOSTRAR) {
        printf("\nDatos originales: ");
        PrintData(base, n);
    }

    printf("\nIniciando %d hilos simultáneos para N = %d elementos...\n", NUM_HILOS, n);

    /* Reiniciar el estado compartido (la función puede llamarse varias veces) */
    arrancar = 0;
    lugar_fin = 0;

    pthread_t hilos[NUM_HILOS];
    int creados = 0;
    for (int i = 0; i < NUM_HILOS; i++) {
        if (pthread_create(&hilos[i], NULL, worker, &tareas[i]) != 0) {
            perror("Error al crear hilo");
            break;
        }
        creados++;
    }

    /* Dar la señal de salida a todos los hilos a la vez */
    double inicio = get_time_seconds();
    pthread_mutex_lock(&mutex_inicio);
    arrancar = 1;
    pthread_cond_broadcast(&cond_inicio);
    pthread_mutex_unlock(&mutex_inicio);

    for (int i = 0; i < creados; i++)
        pthread_join(hilos[i], NULL);
    double total = get_time_seconds() - inicio;

    if (creados < NUM_HILOS) {
        for (int i = 0; i < NUM_HILOS; i++) FreeData(tareas[i].arreglo);
        return 0;
    }

    printf("\nMétodo       |     Tiempo (s) |  Tiempo (ms) | Verificación\n");
    printf("-------------+----------------+--------------+-------------\n");
    int todos_correctos = 1, todos_iguales = 1;
    for (int i = 0; i < NUM_HILOS; i++) {
        int ok = !tareas[i].fallo && IsSorted(tareas[i].arreglo, n);
        const char *estado = tareas[i].fallo ? "FALLÓ (sin memoria)"
                           : ok              ? "CORRECTO"
                                             : "ERROR DE ORDEN";
        if (!ok) todos_correctos = 0;
        if (i > 0 && memcmp(tareas[i].arreglo, tareas[0].arreglo, (size_t)n * sizeof(int)) != 0)
            todos_iguales = 0;

        printf("%-12s | %14.6f | %12.3f | %s\n",
               tareas[i].nombre, tareas[i].tiempo_segundos,
               tareas[i].tiempo_segundos * 1000.0, estado);
    }

    if (n <= MAX_MOSTRAR) {
        printf("\nDatos ordenados:  ");
        PrintData(tareas[0].arreglo, n);
    }

    printf("\nLos 4 métodos dieron el mismo resultado: %s\n", todos_iguales ? "SÍ" : "NO");
    printf("Tiempo total de la ejecución paralela (pared): %.6f s\n", total);

    for (int i = 0; i < NUM_HILOS; i++) FreeData(tareas[i].arreglo);
    return todos_correctos;
}
