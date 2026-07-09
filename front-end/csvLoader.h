#ifndef __csvLoader_h__
#define __csvLoader_h__

<<<<<<< HEAD
#include <stdio.h>
#include "zonesADT.h"
#include "statsADT.h"
=======
#include <headers.h>
>>>>>>> refs/remotes/origin/main

typedef enum {ID_COL = 0, BOROUGH_COL = 1, NAME_COL = 2} Idx;

/* Carga de datos */

int loadZones(FILE *fp, zonesADT zones, Idx cols);

<<<<<<< HEAD
int loadTrips(FILE *fp, statsADT stats);
=======
void loadTrips(FILE *fp, taxiADT taxi);
>>>>>>> refs/remotes/origin/main

#endif