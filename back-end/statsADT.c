#include <stdlib.h>
#include <stdio.h>

#include "statsADT.h"
#include "zonesADT.h"
#include "common.h"

#include "query1.h"
#include "query2.h"
#include "query3.h"
// Inserte las estructruras para las queries aquí

struct statsCDT{
    
    zonesADT zones;

    super_vec_strings* q1;  //la estructura del query 1
    vec_max_dist* q2;  //la estructura del query 2
    vec_barrios* q3;  //la estructura del query 3

};

statsADT newStats(zonesADT zones)
{
    statsADT temp=malloc(sizeof(struct statsCDT));
    if (temp==NULL)
    {
        puts("ERROR AL ASIGNAR MEMORIA AL newStats");
        exit(1);
    }
    temp->q1=crear_super_vec_strings(); //inicializa un puntero a las tres estructuras que van a ir en paralelo
    temp->q2=crear_vec_max_dist();
    temp->q3=crear_vec_barrios();
    temp->zones=zones;
    return temp;
}

void freeStats(statsADT stats)
{
    liberar_super(stats->q1);  //el puntero a la estructura del query 1
    liberar_vec_max_dist(stats->q2);  //el puntero a la estructura del query 2
    liberar_vec_barrios(stats->q3);  //libera la estructura del query 3
    free(stats);  //que se libere a si mismo
}


int addTrip(statsADT stats, TripData trip)
{
    ZoneData pickupPoint;
    ZoneData dropOffPoint;

    int pick = getZoneData(stats->zones, trip.pickup, &pickupPoint);
    int drop = getZoneData(stats->zones, trip.dropoff, &dropOffPoint);

    if (!pick || !drop)
        return ERROR;


    añadir_par(stats->q1,
               pickupPoint.name,
               dropOffPoint.name);


    info temp;

    temp.llegada = dropOffPoint.name;
    temp.dia = trip.day;
    temp.mes = trip.month;
    temp.año = trip.year;
    temp.hora = trip.hour;
    temp.minuto = trip.minute;
    temp.segundo = trip.second;


    if (pickupPoint.insideCity)
    {
        registrar_dist(stats->q2,
                       pickupPoint.name,
                       &temp,
                       trip.miles);

        registrar_viaje(stats->q3,
                        pickupPoint.borough,
                        trip.hour,
                        trip.hasTips,
                        trip.hasTolls,
                        trip.hasExtra,
                        trip.total);
    }

    return OK;
}

