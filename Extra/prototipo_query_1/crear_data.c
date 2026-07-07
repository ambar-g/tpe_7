#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CARACTERES 100
#define CANT_LUGARES 15

int main() {
    int lineas_totales = 100000;
    const char lugares[15][100] = {
        "Buenos Aires", "Mendoza", "Bariloche", "Cordoba", "Salta",
        "Rosario", "Ushuaia", "Mar del Plata", "San Juan", "Neuquen",
        "Tucuman", "Jujuy", "Puerto Madryn", "El Calafate", "Posadas"
    };

    srand(time(NULL));

    FILE *archivo = fopen("rutas_aleatorias.csv", "w");
    if (archivo == NULL) {
        perror("Error al crear el archivo");
        return EXIT_FAILURE;
    }

    // Escribir encabezado
    fprintf(archivo, "SALIDA;LLEGADA\n");

    // Generar líneas aleatorias
    for (int i = 0; i < lineas_totales; i++) {
        // Seleccionar índices al azar entre 0 y (CANT_LUGARES - 1)
        int indice_salida = rand() % CANT_LUGARES;
        int indice_llegada = rand() % CANT_LUGARES;

        fprintf(archivo, "%s;%s\n", lugares[indice_salida], lugares[indice_llegada]);
    }

    fclose(archivo);
    printf("Archivo 'rutas_aleatorias.csv' generado con %d lineas aleatorias.\n", lineas_totales);

    return EXIT_SUCCESS;
}