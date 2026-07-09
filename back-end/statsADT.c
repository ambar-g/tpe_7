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

statsADT newStats(zonesADT zones)
{
    statsADT temp=malloc(sizeof(struct statsCDT));
    if (temp==NULL)
    {
        puts("ERROR AL ASIGNAR MEMORIA AL newStats");
        exit(1);
    }
    temp->q1=crear_super_vec_strings();  //inicializa un puntero a las tres estructuras que van a ir en paralelo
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





// struct statsCDT{
    
//     zonesADT zones;

//     super_vec_strings* q1;  //la estructura del query 1
//     vec_max_dist* q2;  //la estructura del query 2
//     vec_barrios* q3;  //la estructura del query 3

// };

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
 
    ZoneData* pickupPoint=malloc(ZoneData);  //donde se almacenará la información de la zona de salida
    ZoneData* dropOffPoint=malloc(ZoneData)
    getZoneData(stats->zone, trip.pickup,pickupPoint);
    getZoneData(stats->zone, trip.dropoff,dropOffPoint);  //ahora ya pickup point y drop of point tienen los char* y trip tiene el resto

    añadir_par(stats->q1, pickupPoint->borough,dropOffPoint->borough);  //para el query 1
    
    //hay que armarse un info*
    info* temp=malloc(sizeof(info));  //está definido en query 2
  
    //esta debería ser toda la info que nescesita
    temp->llegada=dropOppPoint->borough; temp->dia=trip->day;temp->mes=trip->month;temp->años=trip->year;temp->hora=trip->hour;temp->minuto=trip->minute;temp->segundo=trip->second;
    
    if (pickupPoint->insideCity && dropOffPoint->insideCity)  //ambos puntos están adentro de la ciudad
    {
        registrar_dist(stats->q2,pickupPoint->borough,temp,trip.miles);  //ya está el query 2
        registrar_viaje(stats->q3,pickupPoint->name,trip.hour,trip.hasTips,trip.hasTolls,trip.hasExtra,trip.total) //ya está el query 3
    }
    

    
    //registrar_viaje(vec_barrios* barrios, char* elem, int hora,int propina,int aduana,int extra,double monto)

//     typedef struct{

//     char borough[BOROUGH_DIM];
//     char name[ZONE_DIM];
//     int insideCity;

// } ZoneData;





    // doQuery1(stats, trip.pickup, trip.dropoff);
    // doQuery2(stats, ...);
    // doQuery3(stats, ...);
}

