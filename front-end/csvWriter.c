#include <stdio.h>
#include <stdlib.h>

#include "zonesADT.h"
#include "statsADT.h"
#include "common.h"

#define HOURS_COUNT  24

int writeQuery1(statsADT stats, char * fileName)
{
    FILE* file=fopen(fileName,"w");
    if (file == NULL)
    {
        return ERROR; // error al escribir el file
    }

    fputs("pickUpZone;dropOffZone;totalTrips\n",file); // el nombre de las columnas

    size_t pickUpCount = getPickUpCount(stats);
    for (size_t i = 0; i < pickUpCount; i++)
    {
        size_t dropOffCount = getDropOffCount(stats, i);
        for (size_t j = 0; j < dropOffCount; j++)
        {
            Query1Row row;
            getQuery1Row(stats, i, j, &row);
            fprintf(file, "%s;%s;%zu\n", row.pickUpZone, row.dropOffZone, row.totalTrips);
        }
    }
    fclose(file);
    return OK;
}

int writeQuery2(statsADT stats, char * fileName)
{
    FILE* file = fopen(fileName,"w");
    if (file == NULL)
    {
        return ERROR;
    }
    fputs("pickUpZone;longestDropOffZone;longestTripDate;longestTripMiles\n",file);  // los encabezados

    size_t longTripCount = getLongestTripsCount(stats);
    for (size_t i = 0; i < longTripCount; i++)
    {
        Query2Row row; 
        getQuery2Row(stats, i, &row);
        fprintf(file, "%s;%s;%02d/%02d/%04d %02d:%02d:%02d;%.2f\n", row.pickUpZone, row.dropOffZone, row.day, row.month, row.year, row.hour, row.minute, row.second, row.miles);
    }

    fclose(file);

    return OK;
}

int writeQuery3(statsADT stats, char * fileName)
{
    FILE* file = fopen(fileName,"w");
    if (file == NULL)
    {
        return ERROR;
    }
    fputs("pickUpBorough;pickUpHour;avgTotalWithTips;avgTotalWithTolls;avgTotalWithExtraCharges\n",file);  // el encabezado

    size_t boroughCount = getBoroughCount(stats);
    for (size_t i = 0; i < boroughCount; i++)
    {  

        for (size_t j = 0; j < HOURS_COUNT; j++)  // una por cada hora
        {
            Query3Row row;
            getQuery3Row(stats, i, j, &row);
            if (row.tips.hasData != 0 || row.tolls.hasData != 0 || row.extra.hasData != 0)   // no está vacío así que hay que escribir aunque sea un campo
            {
               fprintf(file, "%s;%d;", row.pickUpBorough, row.hour);
               (row.tips.hasData) ? (fprintf(file, "%.2f;", row.tips.average)) : (fprintf(file, "N/A;"));
               (row.tolls.hasData) ? (fprintf(file, "%.2f;", row.tolls.average)) : (fprintf(file, "N/A;")); 
               (row.extra.hasData) ? (fprintf(file, "%.2f\n", row.extra.average)) : (fprintf(file, "N/A\n"));
            }
            // else, hay que saltear la linea
        }
    }
    fclose(file);
    return OK;
}