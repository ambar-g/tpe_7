#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#include "query3.h"
#include "common.h"
#include "queryCommon.h"

#define CANT_HOURS  24

typedef struct trips
{
    double totalSum;
    size_t totalTrips;

} AverageData;

typedef struct hour
{
    AverageData tips;
    AverageData tolls;
    AverageData extra;

} HourStats;

typedef struct boroughInfo
{
    char * boroughName;  //el nombre del barrio 
    HourStats hours[CANT_HOURS];  //la poscicion ya te dice la hora

} Borough;

struct query3
{
    Borough* boroughVec;  //vector de pares barrio / vec_horarios
    size_t boroughDim;
    size_t boroughCap;
};

typedef struct query3 * TQuery3;

TQuery3 initQuery3(void)
{   //iniciliza la estructura
    TQuery3 new = calloc(1, sizeof(struct query3));
    if (new == NULL)
    {
        return NULL;
    }
    return new;
}

static int findBorough(TQuery3 q3, char * borough, int * idx)  //devuelve el índice o sino -1 si es que hay que ampliar
{   
    if(q3->boroughDim == 0){
        *idx = 0;
        return NOT_FOUND;
    }
    int left = 0, right = q3->boroughDim - 1;

    while (left <= right)
    {   
        int mid = (left + right) / 2;
        int cmp = strcmp(borough,q3->boroughVec[mid].boroughName);
        if (cmp == 0)
        {
            //se encontró
            return mid;
        }
        if (cmp < 0)  //hay que pasar la mitad inferior
        {
            right = mid - 1;
        }
        else  //hay que pasar la derecha superior
        {
            left = mid + 1;
        }

    }//no está dentro, paso su ubicación por indice
    *idx = left;  //este es el índice al cual hay que añadirle y desplazar todo el resto a la derecha
    return NOT_FOUND;
}

static int addBorough(TQuery3 q3, char * borough, int idx)
{
    if (q3->boroughDim == q3->boroughCap)
    {
        size_t newCap;
        if (q3->boroughCap == 0)
        {
            newCap = INITIAL_CAP;
        }
        else
        {
            newCap = q3->boroughCap * 2;  //duplica la memoria alocada
        }
        Borough * aux = realloc(q3->boroughVec,q3->boroughCap * sizeof(Borough));
        if (aux == NULL){
            return ERROR;
        }
        q3->boroughCap = newCap;
        q3->boroughVec = aux;
    }  //ya hay memoria, ahora hay que deplazar todo uno a la derecha
    for (size_t i = q3->boroughDim; i > idx; i--)
    {
        q3->boroughVec[i] = q3->boroughVec[i - 1];  //deplazo todo uno a la derecha abriendo el espacio "indice"
    }
    q3->boroughVec[idx].boroughName = strdup(borough);   
    HourStats empty = {0};  //trucaso que encontré para evitar hacer todo manualmente y hacer un quilombo de código,  setea todo en cero
    for (size_t j = 0; j < CANT_HOURS; j++)  // 24 celdas horarias con todo inicializado en 0
    {
        q3->boroughVec[idx].hours[j] = empty;
    }
    q3->boroughDim++;
    return OK;
}

void doQuery3(TQuery3 q3, char * borough, int hour, int hasTips, int hasTolls, int hasExtraCharges, double total)  //el contenido a buscar/añadir y las tres banderas
{
    //viaje ya está registrado,  hay que sumarle nomas ahora
    int idx, num;
    num = findBorough(q3, borough, &idx);
    if (num == NOT_FOUND)
    {   //hay que ampliar
        addBorough(q3, borough, idx);
        num = idx;
    }

    //ahora vienen las sumas
    if (hasTips)
    {
        q3->boroughVec[num].hours[hour].tips.totalSum += total;
        q3->boroughVec[num].hours[hour].tips.totalTrips++;
    }
    if (hasTolls)
    {
        q3->boroughVec[num].hours[hour].tolls.totalSum += total;
        q3->boroughVec[num].hours[hour].tolls.totalTrips++;
    }
    if (hasExtraCharges)
    {
        q3->boroughVec[num].hours[hour].extra.totalSum += total;
        q3->boroughVec[num].hours[hour].extra.totalTrips++;
    }
    return;
}

void freeQuery3(TQuery3 q3)
{
    if (q3 == NULL)
    {
        return;
    }
    for (size_t i = 0; i < q3->boroughDim; i++)
    {
        free(q3->boroughVec[i].boroughName);
    }
    free(q3->boroughVec);
    free(q3);
    return;
}

int writeQuery3(TQuery3 q3, char * fileName)
{
    FILE* file = fopen(fileName,"w");
    if (file == NULL)
    {
        return ERROR;
    }
    fputs("pickUpBorough;pickUpHour;avgTotalWithTips;avgTotalWithTolls;avgTotalWithExtraCharges\n",file);  //el encabezado

    for (size_t i = 0; i < q3->boroughDim; i++)  //copiado del visualizador
    {   //para iterar por la principal,  

        for (size_t j=0; j < CANT_HOURS; j++)  //una por cada hora
        {
            HourStats* temp = &( q3->boroughVec[i].hours[j]);  //la dirección de memoria de la celda actual a inspeccionar
            if (temp->tips.totalTrips != 0 || temp->tolls.totalTrips != 0 || temp->extra.totalTrips != 0)   //no está vacío así que hay que escribir aunque sea un campo
            {  //me rompia la cabeza con como hacerlo limpio (dado que uno es %d y el otro %s) pero me acordé que printf (y fprintf) solo graban 
               //el final de linea cuando yo lo digo asó que puedo correr tres condicionales y recién al final poner el salto de linea
               fprintf(file, "%s;%d;", q3->boroughVec[i].boroughName, j);
               (temp->tips.totalTrips) ? (fprintf(file, "%.2f;", floor(100 * temp->tips.totalSum / temp->tips.totalTrips) / 100)) : (fprintf(file, "N/A;"));  //hay propina
               (temp->tolls.totalTrips) ? (fprintf(file, "%.2f;", floor(100 * temp->tolls.totalSum / temp->tolls.totalTrips) / 100)) : (fprintf(file, "N/A;"));  //hay aduana 
               (temp->extra.totalTrips) ? (fprintf(file, "%.2f\n", floor(100 * temp->extra.totalSum / temp->extra.totalTrips) / 100)) : (fprintf(file, "N/A\n"));  //hay extra y el espacio final
            }
            //else, hay que saltear la linea
        }
    }
    fclose(file);
    return OK;
}


//unicas 4 funciones de acceso por fuera:  Inicializar, añadir, guardar en csv y liberar