#ifndef __csvLoader_h__
#define __csvLoader_h__

#include <headers.h>

#define MAXLINE 1024

/* Carga de datos (tanto para NYC como para CHI) */

void loadZones(FILE *fp, taxiADT taxi);

void loadTrips(FILE *fp, taxiADT taxi);

#endif