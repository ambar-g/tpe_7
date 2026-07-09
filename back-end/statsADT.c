#include <stdlib.h>

#include "statsADT.h"
#include "zonesADT.h"

// Inserte las estructruras para las queries aquí

struct statsCDT{
    
    zonesADT zones;

    struct query1 q1;
    struct query2 q2;
    struct query3 q3;

};

statsADT newStats(zonesADT zones);

void freeStats(statsADT stats);

int addTrip(statsADT stats, TripData trip){
    /* Recibe la información de un viaje y llama a las tres queries para agregarlo */
    doQuery1(stats, trip.pickup, trip.dropoff);
    doQuery2(stats, ...);
    doQuery3(stats, ...);
}

static int doQuery1(statsADT stats, int pickUpId, int dropOffId);

static int doQuery2(statsADT stats, int pickUpId, int dropOffId, int day, int month, int year, int hour, int minute, int second, double miles);

static int doQuery3(statsADT stats, int pickUpId, int hour, double total, int hasTips, int hasTolls, int hasExtraCharges);