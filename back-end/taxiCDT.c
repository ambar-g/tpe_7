#include <stdlib.h>
#include <string.h>

#include "taxiADT.h"

typedef struct {

    int id;
    char borough[14];
    char zone[46];

} Zone;

typedef struct {

    /* fecha */

    int day;
    int month;
    int year;

    /* hora */

    int hour: 5;
    int minute;
    int second;

    /* info del viaje */

    int duration;
    double miles;

    int pickup;
    int dropoff;

    /* info del pago */

    char payment[15];

    int hasTips: 1;
    int hasTolls: 1;
    int hasExtra: 1;

    double fare;
    double total;

} Trip;

struct taxiCDT {

    /* zonas */

    Zone * zones;
    size_t zoneDim;
    size_t zoneCap;

    /* viajes */

    Trip * trips;
    size_t tripDim;
    size_t tripCap;

};