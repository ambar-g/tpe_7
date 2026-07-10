#include <stdlib.h>
#include <stdio.h>

#include "statsADT.h"
#include "zonesADT.h"
#include "common.h"

struct statsCDT{
    
    zonesADT zones;

    TQuery1 q1;  //la estructura del query 1
    TQuery2 q2;  //la estructura del query 2
    TQuery3 q3;  //la estructura del query 3

};

statsADT newStats(zonesADT zones)
{
    statsADT new = malloc(sizeof(struct statsCDT));
    if (new == NULL)
    {
        return NULL;
    }
    new->q1=initQuery1(); //inicializa las tres queries que van a ir en paralelo
    new->q2=initQuery2();
    new->q3=initQuery3();
    new->zones = zones;
    return new;
}

void freeStats(statsADT stats)
{
    freeQuery1(stats->q1);
    freeQuery2(stats->q2);
    freeQuery3(stats->q3);
    free(stats);  //que se libere a si mismo
}

int addTrip(statsADT stats, TripData trip)
{
    ZoneData pickupPoint;
    ZoneData dropOffPoint;

    int pick = getZoneData(stats->zones, trip.pickup, &pickupPoint);
    int drop = getZoneData(stats->zones, trip.dropoff, &dropOffPoint);

    if (!pick || !drop){ // Si alguna de las zonas no existe, error
        return ERROR;
    }
    /* Llamamos a la query 1 */
    doQuery1(stats->q1, pickupPoint.name, dropOffPoint.name);

    struct tripInfo temp;

    temp.dropOffZone = dropOffPoint.name;
    temp.day = trip.day;
    temp.month = trip.month;
    temp.year = trip.year;
    temp.hour = trip.hour;
    temp.minute = trip.minute;
    temp.second = trip.second;

    /* Llamamos a la query 2 y a la query 3 */
    if (pickupPoint.insideCity) // Solo si están dentro de la ciudad
    {
        doQuery2(stats->q2, pickupPoint.name, &temp, trip.miles);
        doQuery3(stats->q3, pickupPoint.borough, trip.hour, trip.hasTips, trip.hasTolls, trip.hasExtra, trip.total);
    }

    return OK;
}

TQuery1 getQuery1Data(statsADT stats){
    return stats->q1;
}

TQuery2 getQuery2Data(statsADT stats){
    return stats->q2;
}

TQuery3 getQuery3Data(statsADT stats){
    return stats->q3;
}
