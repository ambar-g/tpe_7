#include <stdio.h>
#include <stdlib.h>

#include "zonesADT.h"
#include "statsADT.h"
#include "common.h"

#define CANT_HOURS  24

int writeQuery1(statsADT stats, char * fileName)
{
    FILE* file=fopen(fileName,"w");
    if (file == NULL)
    {
        return ERROR; // error al escribir el file
    }

    fputs("pickUpZone;dropOffZone;totalTrips\n",file); //el nombre de las columnas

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

int writeQuery2(statsADT stats, char * fileName)  //de vuelta, es casi un calco de la de la de visualiza
{
    FILE* file = fopen(fileName,"w");
    if (file == NULL)
    {
        return ERROR;
    }
    fputs("pickUpZone;dropOffZone;longestTripDate;longestTripMiles\n",file);  //los encabezados

    size_t longTripCount = getLongestTripsCount(stats);
    for (int i = 0; i < longTripCount; i++)
    {
        Query2Row row; 
        getQuery2Row(stats, i, &row);
        fprintf(file, "%s;%s;%02d/%02d/%04d %02d:%02d:%02d;%.2f\n", row.pickUpZone, row.dropOffZone, row.day, row.month, row.year, row.hour, row.minute, row.second, floor(row.miles * 100) / 100);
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
    fputs("pickUpBorough;pickUpHour;avgTotalWithTips;avgTotalWithTolls;avgTotalWithExtraCharges\n",file);  //el encabezado

    size_t boroughCount = getBoroughCount(stats);
    for (size_t i = 0; i < boroughCount; i++)  //copiado del visualizador
    {   //para iterar por la principal,  

        for (size_t j = 0; j < CANT_HOURS; j++)  //una por cada hora
        {
            Query3Row row;
            getQuery3Row(stats, i, j, &row);  //la dirección de memoria de la celda actual a inspeccionar
            if (row.tips.hasData != 0 || row.tolls.hasData != 0 || row.extra.hasData != 0)   //no está vacío así que hay que escribir aunque sea un campo
            {  //me rompia la cabeza con como hacerlo limpio (dado que uno es %d y el otro %s) pero me acordé que printf (y fprintf) solo graban 
               //el final de linea cuando yo lo digo asó que puedo correr tres condicionales y recién al final poner el salto de linea
               fprintf(file, "%s;%d;", row.pickUpBorough, row.hour);
               (row.tips.hasData) ? (fprintf(file, "%.2f;", row.tips.average)) : (fprintf(file, "N/A;"));  //hay propina
               (row.tolls.hasData) ? (fprintf(file, "%.2f;", row.tolls.average)) : (fprintf(file, "N/A;"));  //hay aduana 
               (row.extra.hasData) ? (fprintf(file, "%.2f\n", row.extra.average)) : (fprintf(file, "N/A\n"));  //hay extra y el espacio final
            }
            //else, hay que saltear la linea
        }
    }
    fclose(file);
    return OK;
}