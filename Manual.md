# mord.h Libreria de Metodos de Ordenamiento

#### Creado por alumnos de la materia de ESD

Esta libreria contiene funciones para los siguientes métodos de ordenamiento: 

* Burbuja
* Inserción
* Selección
* Quicksort
* ShellSort
* Radix

### 1. Como usar la librería

````c
#include "lib/mord/mord.h"
#include "lib/sindata/sindata.h" // librer+ia para generar arreglos con numeros aleatorios

int main(){
    int* arr = sindata(1000);
    arr = Quicksort(arr,0,1000);
    return 0;
}