#ifndef __csvLoader_h__
#define __csvLoader_h__

#include <stdio.h>
#include "zonesADT.h"
#include "statsADT.h"

typedef enum {ID_COL = 0, BOROUGH_COL = 1, NAME_COL = 2} Idx;

/* Carga de datos */

int loadZones(FILE *fp, zonesADT zones, Idx cols);

int loadTrips(FILE *fp, statsADT stats);

#endif