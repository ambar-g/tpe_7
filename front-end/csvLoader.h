#ifndef __csvLoader_h__
#define __csvLoader_h__

#include <stdio.h>
#include "zonesADT.h"
#include "statsADT.h"

#define MAX_ZONE_FIELDS 3
#define MAX_TRIP_FIELDS 16

typedef enum {ID_COL = 0, BOROUGH_COL, NAME_COL} Idx;

enum {
    PICKUP_DAY_COL = 0,
    PICKUP_MONTH_COL,
    PICKUP_YEAR_COL,
    PICKUP_HOUR_COL,
    PICKUP_MINUTE_COL,
    PICKUP_SECOND_COL,
    DURATION_COL,
    DISTANCE_COL,
    PU_LOCATION_COL,
    DO_LOCATION_COL,
    PAYMENT_COL,
    TIPS_COL,
    TOLLS_COL,
    EXTRA_CHARGES_COL,
    FARE_COL,
    TOTAL_COL,
};

/* Carga de datos */

int loadZones(FILE *fp, zonesADT zones, Idx cols[]);

int loadTrips(FILE *fp, statsADT stats, int cols[]);

#endif