#include <stdlib.h>

#include "statsADT.h"
#include "zonesADT.h"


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

statsADT newStats(zonesADT zones);

void freeStats(statsADT stats)
{
    liberar_super(stats->q1);  //el puntero a la estructura del query 1
    liberar_vec_max_dist(stats->q2);  //el puntero a la estructura del query 2
    liberar_vec_barrios(stats->q3);  //libera la estructura del query 3
    free(zones);  //que se libere a si mismo
}


// typedef struct{

//     int day, month, year;
//     int hour, minute, second;
//     int duration;
//     double miles;

//     int pickup;
//     int dropoff;

//     char payment[PAYMENT_DIM];
//     int hasTips;
//     int hasTolls;
//     int hasExtra;
//     double fare;
//     double total;

// } TripData;
int addTrip(statsADT stats, TripData trip){
    /* Recibe la información de un viaje y llama a las tres queries para agregarlo */
    añadir_par(stats->q1, char* salida,char* llegada)




    // doQuery1(stats, trip.pickup, trip.dropoff);
    // doQuery2(stats, ...);
    // doQuery3(stats, ...);
}

static int doQuery1(statsADT stats, int pickUpId, int dropOffId);

static int doQuery2(statsADT stats, int pickUpId, int dropOffId, int day, int month, int year, int hour, int minute, int second, double miles);

static int doQuery3(statsADT stats, int pickUpId, int hour, double total, int hasTips, int hasTolls, int hasExtraCharges);