<<<<<<< HEAD
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <assert.h>

#include "zonesADT.h"
#include "statsADT.h"
#include "csvLoader.h"
#include "csvWriter.h"
=======
#include <headers.h>
>>>>>>> refs/remotes/origin/main

#define EXPECTED_ARGS   3

#define ERROR   1
#define OK  0

int main(int argc, char *argv[]){

Idx cols[3];
const char * outside;

#ifdef NYC  //TODO: Cargar los indices correctos según cada csv.

cols[ID_COL] = 0;
cols[BOROUGH_COL] = 1;
cols[NAME_COL] = 2;
outside = "N/A";

#elif CHI

cols[ID_COL] = 0;
cols[BOROUGH_COL] = 2;
cols[NAME_COL] = 1;
outside = "OUTSIDE OF CHICAGO";

#endif

    /* Creación del sistema de taxis */

    zonesADT zones = newZones(outside);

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

    loadZones(zonesFile, zones, cols);

    fclose(zonesFile);

    /* Procesamiento del archivo trips */

    FILE *tripsFile = fopen(argv[1], "r");

    if (tripsFile == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo de viajes.\n");
        return ERROR;
    }

    loadTrips(tripsFile, zones);

    /* Liberación */

    freeZones(zones);

    return OK;
}