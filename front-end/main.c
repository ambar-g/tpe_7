#include <stdio.h>
#include <stdlib.h>

#include "zonesADT.h"
#include "statsADT.h"
#include "csvLoader.h"
#include "csvWriter.h"

#define MAX_TRIP_FIELDS 16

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

int tripCols[MAX_TRIP_FIELDS];

#ifdef NYC

cols[PICKUP_DAY_COL] = 0;
cols[PICKUP_MONTH_COL] = 1;
cols[PICKUP_YEAR_COL] = 2;
cols[PICKUP_HOUR_COL] = 3;
cols[PICKUP_MINUTE_COL] = 4;
cols[PICKUP_SECOND_COL] = -1; // NYC no tiene segundos
cols[DURATION_COL] = 5;
cols[DISTANCE_COL] = 6;
cols[PU_LOCATION_COL] = 7;
cols[DO_LOCATION_COL] = 8;
cols[PAYMENT_COL] = 9;
cols[TIPS_COL] = 10;
cols[TOLLS_COL] = 11;
cols[EXTRA_CHARGES_COL] = 12;
cols[FARE_COL] = 13;
cols[TOTAL_COL] = 14;

#elif CHI

cols[PICKUP_DAY_COL] = 0;
cols[PICKUP_MONTH_COL] = 1;
cols[PICKUP_YEAR_COL] = 2;
cols[PICKUP_HOUR_COL] = 3;
cols[PICKUP_MINUTE_COL] = 4;
cols[PICKUP_SECOND_COL] = 5;
cols[DURATION_COL] = 6;
cols[DISTANCE_COL] = 7;
cols[PU_LOCATION_COL] = 8;
cols[DO_LOCATION_COL] = 9;
cols[PAYMENT_COL] = 10;
cols[TIPS_COL] = 11;
cols[TOLLS_COL] = 12;
cols[EXTRA_CHARGES_COL] = 13;
cols[FARE_COL] = 14;
cols[TOTAL_COL] = 15;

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

    // /* Procesamiento del archivo trips */

    // FILE *tripsFile = fopen(argv[1], "r");

    // if (tripsFile == NULL) {
    //     fprintf(stderr, "No se pudo abrir el archivo de viajes.\n");
    //     return ERROR;
    // }

    // loadTrips(tripsFile, zones);

    /* Liberación */

    freeZones(zones);

    puts("OK!");

    return OK;
}