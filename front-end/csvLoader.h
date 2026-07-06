#ifndef __csvLoader_h__
#define __csvLoader_h__

#include "taxiADT.h"

#define MAXLINE 1024

/* Carga de datos (tanto para NYC como para CHI) */

void loadZones(FILE *fp, taxiADT taxi);

void processTrips(FILE *fp, taxiADT taxi);

#endif