#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "taxiADT.h"

#define BLOCK   50

#define ERROR   0
#define OK   1

typedef struct {

    int id;
    char borough[23];
    char name[46];
    int insideCity;

} Zone;

typedef struct {

    /* fecha */

    int day;
    int month;
    int year;

    /* hora */

    int hour;
    int minute;
    int second;

    /* info del viaje */

    int duration;
    double miles;

    int pickup;
    int dropoff;

    /* info del pago */

    char payment[15];

    int hasTips;
    int hasTolls;
    int hasExtra;

    double fare;
    double total;

} Trip;

typedef struct{

    char pickUpZone[46];
    char dropOffZone[46];
    size_t totalTrips;

} Q1Data;

struct q1Node{
    Q1Data line;
    struct q1Node * next;
}

typedef struct q1Node * Q1List;

typedef struct{

   char pickUpZone[46];
   char longestDropOffZone[46];

    int day;
    int month;
    int year;
    int hour;
    int minute;
    int second;

   double longestTripMiles;

} Q2Data;

struct q2Node{
    Q2Data line;
    struct q2Node * next;
}

typedef struct q2Node * Q2List;

typedef struct{

    char pickUpBorough[23];
    int pickUpHour;
    double avgTotalWithTips;
    double avgTotalWithTolls;
    double avgTotalWithExtraCharges;

} Q3Data;

struct q3Node{
    Q3Data line;
    struct q3Node * next;
} 

typedef struct q3Node * Q3List;

struct taxiCDT {

    /* zonas */

    Zone * zones;
    size_t zoneDim;
    size_t zoneCap;

    /* queries */

    Q1List q1;
    Q2List q2;
    Q3List q3;

};

taxiADT createSystem(void){
    taxiADT new = calloc(1, sizeof(struct taxiCDT));
    if(new == NULL){
        return NULL;
    }
    return new;
}

void freeSystem(taxiADT ts){
    if(ts == NULL) return;
    free(ts->zones);
    free(ts);
}

int addZone(taxiADT ts, int id, const char * name, const char * borough, const char * outside){
    // Primero verifico si necesitamos más espacio
    if(ts->zoneDim == ts->zoneCap){
        ts->zoneCap += BLOCK;

        Zone * aux = realloc(ts->zones, ts->zoneCap * sizeof(Zone));

        if(aux == NULL){
            return ERROR;
        }
        ts->zones = aux;
    }
    // Agrego una nueva zona al vector de zonas
    ts->zones[ts->zoneDim].id = id;
    strcpy(ts->zones[ts->zoneDim].borough, borough);
    strcpy(ts->zones[ts->zoneDim].name, name);
    ts->zones[ts->zoneDim].insideCity = (strcmp(borough, outside) != 0);
    ts->zoneDim++;

    return OK;
}