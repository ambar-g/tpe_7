#include <headers.h>
#include "taxiADT.h"

#define EXPECTED_ARGS   3

#define ERROR   1
#define OK  0

int main(int argc, char *argv[]) {

    /* Creación del sistema de taxis */

    taxiADT taxi = createSystem();

    if (argc != EXPECTED_ARGS) {
        fprintf(stderr, "Error: cantidad incorrecta de argumentos.\n");
        fprintf(stderr, "Uso correcto: %s <trips.csv> <zones.csv>\n", argv[0]);
        return ERROR;
    }

    FILE *zonesFile = fopen(argv[2], "r");

    if (zonesFile == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo de zonas.\n");
        return ERROR;
    }

    /* Lectura del archivo */

    loadZones(zonesFile, taxi);

    fclose(zonesFile);

    /* Procesamiento del archivo trips */

    FILE *tripsFile = fopen(argv[1], "r");

    if (tripsFile == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo de viajes.\n");
        return ERROR;
    }

    processTrips(tripsFile, taxi);

    /* Liberación */

    freeSystem(taxi);

    return OK;
}