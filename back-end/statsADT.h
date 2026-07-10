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

size_t getPickUpCount(TQuery1 q1);

size_t getDropOffCount(TQuery1 q1, char * pickUp);

/*-----*/
typedef struct {
    char * pickUpZone;
    char * dropOffZone;
    size_t totalTrips
} Query1Row;

Query1Row getQuery1Row(TQuery1 q1, int pickUpPos, int dropOffPos);

/*-----*/
size_t getLongestTripsCount(TQuery2 q2);

typedef struct{
    char * pickUpZone;
    char * dropOffZone;
    char * date;
    double miles;
} Query2Row;

Query2Row getQuery2Row(TQuery2 q2, int longestTripPos);

/*-----*/
size_t getBoroughCount(TQuery3 q3);

typedef struct{
    char * pickUpBorough;
    int hour;
    double avgWithTips;
    double avgWithTolls;
    double avgWithExtra;

} Query3Row;

Query3Row getQuery3Row(TQuery3 q3, int boroughPos);

#endif