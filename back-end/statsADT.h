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

/*-----*/
size_t getPickUpCount(statsADT stats);

size_t getDropOffCount(statsADT stats, int pickUpPos);

typedef struct {
    char * pickUpZone;
    char * dropOffZone;
    size_t totalTrips;
} Query1Row;

int getQuery1Row(statsADT stats, int pickUpPos, int dropOffPos, Query1Row * row);

/*-----*/
size_t getLongestTripsCount(statsADT stats);

typedef struct{
    char * pickUpZone;
    char * dropOffZone;
    
    int year;
    int month;
    int day;
    int hour;
    int minute;
    int second;

    double miles;
} Query2Row;

int getQuery2Row(statsADT stats, int longestTripPos, Query2Row * row);

/*-----*/
size_t getBoroughCount(statsADT stats);

typedef struct{

    int hasData;
    double average;

} AverageResult;

typedef struct{
    char * pickUpBorough;
    int hour;
    AverageResult tips;
    AverageResult tolls;
    AverageResult extra;

} Query3Row;

int getQuery3Row(statsADT stats, int boroughPos, int hour, Query3Row * row);

#endif