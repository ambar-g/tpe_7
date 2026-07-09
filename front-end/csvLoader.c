#include <stdio.h>
#include <stdlib.h>

#include "csvLoader.h"
#include "zonesADT.h"
#include "statsADT.h"

#include "common.h"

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

void loadTrips(FILE *fp, statsADT stats, int tripCols[]){
    /* Lee línea por línea el archivo .csv de viajes */
    char line[MAXLINE];
    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return;
    
    char *fields[MAX_TRIP_FIELDS];

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {
        bool valid = true;
        /* Deberíamos verificar que los datos del csv sean válidos? */
        
            /* Separar campos */
        char *token = strtok(line, ";");

        int i = 0;
        while(token != NULL) {
            fields[i++] = token;
            token = strtok(NULL, ";");
        }


        char *pickup_day = fields[tripCols[PICKUP_DAY_COL]];
        char *pickup_month = fields[tripCols[PICKUP_MONTH_COL]];
        char *pickup_year = fields[tripCols[PICKUP_YEAR_COL]];
        char *pickup_hour = fields[tripCols[PICKUP_HOUR_COL]];
        char *pickup_minute = fields[tripCols[PICKUP_MINUTE_COL]];


        char *pickup_second = NULL;

        // Solo existe en CHI
        if(tripCols[PICKUP_SECOND_COL] != -1)
            pickup_second = fields[tripCols[PICKUP_SECOND_COL]];


        char *duration_minutes = fields[tripCols[DURATION_COL]];
        char *trip_distance = fields[tripCols[DISTANCE_COL]];
        char *pu_location_id = fields[tripCols[PU_LOCATION_COL]];
        char *do_location_id = fields[tripCols[DO_LOCATION_COL]];
        char *payment_type = fields[tripCols[PAYMENT_COL]];
        char *has_tips = fields[tripCols[TIPS_COL]];
        char *has_tolls = fields[tripCols[TOLLS_COL]];
        char *has_extra_charges = fields[tripCols[EXTRA_CHARGES_COL]];
        char *fare_amount = fields[tripCols[FARE_COL]];
        char *total_amount = fields[tripCols[TOTAL_COL]];


        bool valid = true;

        if(!pickup_day || !pickup_month || !pickup_year ||
           !pickup_hour || !pickup_minute ||
           !duration_minutes || !trip_distance ||
           !pu_location_id || !do_location_id ||
           !payment_type || !has_tips ||
           !has_tolls || !has_extra_charges ||
           !fare_amount || !total_amount) {

            valid = false;
        }

        if (valid) {

            int pDay = atoi(fields[tripCols[PICKUP_DAY_COL]]);
            int pMonth = atoi(fields[tripCols[PICKUP_MONTH_COL]]);
            int pYear = atoi(fields[tripCols[PICKUP_YEAR_COL]]);
            int pHour = atoi(fields[tripCols[PICKUP_HOUR_COL]]);
            int pMinute = atoi(fields[tripCols[PICKUP_MINUTE_COL]]);
            int dMinutes = atoi(fields[tripCols[DURATION_COL]]);

            #ifdef NY

                int pSecond = atoi(fields[tripCols[PICKUP_SECOND_COL]]);
                double tripDistance = atof(fields[tripCols[TRIP_DISTANCE_COL]]);
                int puLocationId = atoi(fields[tripCols[PU_LOCATION_COL]]);
                int doLocationId = atoi(fields[tripCols[DO_LOCATION_COL]]);
                int hasTips = atoi(fields[tripCols[TIPS_COL]]);
                int hasTolls = atoi(fields[tripCols[TOLLS_COL]]);
                int hasExtraCharges = atoi(fields[tripCols[EXTRA_CHARGES_COL]]);
                double fareAmount = atof(fields[tripCols[FARE_COL]]);
                double totalAmount = atof(fields[tripCols[TOTAL_COL]]);

                addTrip(stats, pDay, pMonth, pYear, pHour, pMinute,
                        pSecond, dMinutes, tripDistance,
                        puLocationId, doLocationId,
                        fields[tripCols[PAYMENT_COL]],
                        hasTips, hasTolls, hasExtraCharges,
                        fareAmount, totalAmount);

            #endif


            #ifdef CHI

                int tripFeet = atoi(fields[tripCols[DISTANCE_COL]]);
                // Conversión a millas
                double miles = tripFeet/5280.0;  //cuidado que hay que hacer división de float para no perder los datos
                int pickupCensusTract = atoi(fields[tripCols[PU_LOCATION_COL]]);
                int dropoffCensusTract = atoi(fields[tripCols[DO_LOCATION_COL]]);
                double fare = atof(fields[tripCols[FARE_COL]]);
                double tripTotal = atof(fields[tripCols[TOTAL_COL]]);

                addTrip(stats, pDay, pMonth, pYear, pHour, pMinute,
                        dMinutes, tripFeet,
                        pickupCensusTract, dropoffCensusTract,
                        fare,
                        fields[tripCols[PAYMENT_COL]],
                        fields[tripCols[TIPS_COL]],
                        fields[tripCols[TOLLS_COL]],
                        fields[tripCols[EXTRA_CHARGES_COL]],
                        tripTotal);

            #endif
        }
    }
}
