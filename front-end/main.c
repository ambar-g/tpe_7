#include <stdio.h>
#include <stdlib.h>

#include "common.h"
#include "zonesADT.h"
#include "statsADT.h"
#include "csvLoader.h"
#include "csvWriter.h"
#include "htmlExporter.h"

#define EXPECTED_ARGS   3

int main(int argc, char *argv[]){

int chiFlag;

ZoneIdx cols[MAX_ZONE_FIELDS];
const char * outside;

TripIdx tripCols[MAX_TRIP_FIELDS];
int expectedFieldCount;

#ifdef NYC  //TODO: Cargar los indices correctos según cada csv.

chiFlag = FALSE;

cols[ID_COL] = 0;
cols[BOROUGH_COL] = 1;
cols[NAME_COL] = 2;
outside = "Outside of NYC";  //este el chequeo correcto
 
expectedFieldCount = 16;

tripCols[PICKUP_DAY_COL] = 0;
tripCols[PICKUP_MONTH_COL] = 1;
tripCols[PICKUP_YEAR_COL] = 2;
tripCols[PICKUP_HOUR_COL] = 3;
tripCols[PICKUP_MINUTE_COL] = 4;
tripCols[PICKUP_SECOND_COL] = 5; // NYC SI tiene segundos. el printf sirvió para algo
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

#elif CHI

chiFlag = TRUE;

cols[ID_COL] = 0;
cols[BOROUGH_COL] = 2;
cols[NAME_COL] = 1;
outside = "Outside of Chicago";  //este el el chequeo regional correcto

expectedFieldCount = 15;

tripCols[PICKUP_DAY_COL] = 0;
tripCols[PICKUP_MONTH_COL] = 1;
tripCols[PICKUP_YEAR_COL] = 2;
tripCols[PICKUP_HOUR_COL] = 3;
tripCols[PICKUP_MINUTE_COL] = 4;
tripCols[PICKUP_SECOND_COL] = -1;  //CHI NO tiene segundos
tripCols[DURATION_COL] = 5;
tripCols[DISTANCE_COL] = 6;
tripCols[PU_LOCATION_COL] = 7;
tripCols[DO_LOCATION_COL] = 8;
tripCols[FARE_COL] = 9;
tripCols[TIPS_COL] = 10;
tripCols[TOLLS_COL] = 11;
tripCols[EXTRA_CHARGES_COL] = 12;
tripCols[TOTAL_COL] = 13;
tripCols[PAYMENT_COL] = 14;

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

    loadTrips(tripsFile, stats, tripCols, expectedFieldCount, chiFlag);
   
    /* Creación de archivos csv */

    writeQuery1(stats, "query1.csv");
    writeQuery2(stats, "query2.csv");
    writeQuery3(stats, "query3.csv");

    /* Exportación a html */

    exportQuery1(stats, "query1.html");
    exportQuery2(stats, "query2.html");
    exportQuery3(stats, "query3.html");

    /* Liberación */

    freeZones(zones);
    freeStats(stats);

    return 0;
}