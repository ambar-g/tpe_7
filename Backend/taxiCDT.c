#include <stdlib.h>
#include <string.h>

#include "taxiADT.h"

typedef struct {

    int id;

    char * borough;

    char * zone;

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

    int duration;

    double miles;

    int pickup;

    int dropoff;

    char * payment;

    int hasTips;

    int hasTolls;

    int hasExtra;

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