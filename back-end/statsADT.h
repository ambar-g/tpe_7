#ifndef __statsADT_h__
#define __statsADT_h__

#include "zonesADT.h"

#define PAYMENT_DIM 15

typedef struct statsCDT * statsADT;

/* Funciones básicas */
/*------------------*/

statsADT newStats(zonesADT zones);

void freeStats(statsADT stats);

/* Estadística de datos */
/*---------------------*/

typedef struct{

    int day, month, year;
    int hour, minute, second;
    int duration;
    double miles;

    int pickup;
    int dropoff;

    char payment[PAYMENT_DIM];
    int hasTips;
    int hasTolls;
    int hasExtra;
    double fare;
    double total;

} TripData;

/* Agrega un viaje al sistema para ser analizado por las distintas queries */
int addTrip(statsADT stats, TripData trip);

size_t 

#endif