#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#include "csvLoader.h"
#include "zonesADT.h"
#include "statsADT.h"

#include "common.h"

#define NONE -1
#define FEET_TO_MILES 5280.0

#define MAXLINE 1024
#define MAX_FIELDS 3
#define MAX_TRIP_FIELDS 16

int loadZones(FILE *fp, zonesADT zones, Idx cols[])
{
    char line[MAXLINE];

    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return ERROR;

    char *fields[MAX_FIELDS];

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {

        fields[0] = strtok(line, ";");
        fields[1] = strtok(NULL, ";");
        fields[2] = strtok(NULL, ";\n");
        
        if (fields[0] == NULL || fields[1] == NULL || fields[2] == NULL){

            fprintf(stderr, "Línea inválida.\n");

        } else{

            int id = atoi(fields[cols[ID_COL]]);
            int ok = addZone(zones, id, fields[cols[NAME_COL]], fields[cols[BOROUGH_COL]]);
            if(!ok) return ERROR; // error de memoria
        }
    }

    finalizeZones(zones);

    return OK;
}

int loadTrips(FILE *fp, statsADT stats, int tripCols[]){
    /* Lee línea por línea el archivo .csv de viajes */
    char line[MAXLINE];
    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return ERROR;
    
    char *fields[tripCols[MAX]];

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {
        bool valid = true;
        /* Separar campos */
        char *token = strtok(line, ";");

        int i = 0;
        while(token != NULL) {
            fields[i++] = token;
            token = strtok(NULL, ";");
        }

        if(i < tripCols[MAX])
            valid = false;

        TripData trip;

        trip.day = atoi(fields[tripCols[PICKUP_DAY_COL]]);
        trip.month = atoi(fields[tripCols[PICKUP_MONTH_COL]]);
        trip.year = atoi(fields[tripCols[PICKUP_YEAR_COL]]);
        trip.hour = atoi(fields[tripCols[PICKUP_HOUR_COL]]);
        trip.minute = atoi(fields[tripCols[PICKUP_MINUTE_COL]]);
        
        trip.duration = atoi(fields[tripCols[DURATION_COL]]);

        trip.pickup = atoi(fields[tripCols[PU_LOCATION_COL]]);
        trip.dropoff = atoi(fields[tripCols[DO_LOCATION_COL]]);

        trip.fare = atof(fields[tripCols[FARE_COL]]);
        trip.total = atof(fields[tripCols[TOTAL_COL]]);

        // Solo existe en CHI
        if(tripCols[PICKUP_SECOND_COL] != NONE)
            trip.second = atoi(fields[tripCols[PICKUP_SECOND_COL]]);
        else
            trip.second = 0;
        
        strcpy(trip.payment, fields[tripCols[PAYMENT_COL]]);

        if (valid) {
            // No debería hacer falta hacer esto acá porque ya separamos en main
            #ifdef NY
                trip.hasTips = atoi(fields[tripCols[TIPS_COL]]);
                trip.hasTolls = atoi(fields[tripCols[TOLLS_COL]]);
                trip.hasExtra = atoi(fields[tripCols[EXTRA_CHARGES_COL]]);
                trip.miles = atof(fields[tripCols[DISTANCE_COL]]);
            #endif

            #ifdef CHI
                trip.hasTips = (fields[tripCols[TIPS_COL]][0] == 'Y');
                trip.hasTolls = (fields[tripCols[TOLLS_COL]][0] == 'Y');
                trip.hasExtra = (fields[tripCols[EXTRA_CHARGES_COL]][0] == 'Y');
                trip.miles = atoi(fields[tripCols[DISTANCE_COL]]) / FEET_TO_MILES;
            #endif
        }
        addTrip(stats, trip);
    }
    return OK;
}
