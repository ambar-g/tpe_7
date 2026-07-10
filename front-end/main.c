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

tripCols[PICKUP_DAY_COL] = 0;
tripCols[PICKUP_MONTH_COL] = 1;
tripCols[PICKUP_YEAR_COL] = 2;
tripCols[PICKUP_HOUR_COL] = 3;
tripCols[PICKUP_MINUTE_COL] = 4;
tripCols[PICKUP_SECOND_COL] = -1; // NYC no tiene segundos
tripCols[DURATION_COL] = 5;
tripCols[DISTANCE_COL] = 6;
tripCols[PU_LOCATION_COL] = 7;
tripCols[DO_LOCATION_COL] = 8;
tripCols[PAYMENT_COL] = 9;
tripCols[TIPS_COL] = 10;
tripCols[TOLLS_COL] = 11;
tripCols[EXTRA_CHARGES_COL] = 12;
tripCols[FARE_COL] = 13;
tripCols[TOTAL_COL] = 14;
tripCols[MAX] = MAX_TRIP_FIELDS-1;

#elif CHI

tripCols[PICKUP_DAY_COL] = 0;
tripCols[PICKUP_MONTH_COL] = 1;
tripCols[PICKUP_YEAR_COL] = 2;
tripCols[PICKUP_HOUR_COL] = 3;
tripCols[PICKUP_MINUTE_COL] = 4;
tripCols[PICKUP_SECOND_COL] = 5;
tripCols[DURATION_COL] = 6;
tripCols[DISTANCE_COL] = 7;
tripCols[PU_LOCATION_COL] = 8;
tripCols[DO_LOCATION_COL] = 9;
tripCols[PAYMENT_COL] = 10;
tripCols[TIPS_COL] = 11;
tripCols[TOLLS_COL] = 12;
tripCols[EXTRA_CHARGES_COL] = 13;
tripCols[FARE_COL] = 14;
tripCols[TOTAL_COL] = 15;
tripCols[MAX] = MAX_TRIP_FIELDS;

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

    statsADT stats = newStats(zones);

    if (tripsFile == NULL) {
         fprintf(stderr, "No se pudo abrir el archivo de viajes.\n");
         return ERROR;
    }

    loadTrips(tripsFile, stats, tripCols);
   
    /* Liberación */

    freeZones(zones);
    freeStats(stats);

    puts("OK!");

    return OK;
}