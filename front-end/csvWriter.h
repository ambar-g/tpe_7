#ifndef __csvWriter_h__
#define __csvWriter_h__

#include <stdio.h>

#include "zonesADT.h"
#include "statsADT.h"

/* Escritura de los resultados */

int writeQuery1(statsADT stats, char * fileName);

int writeQuery2(statsADT stats, char * fileName);

int writeQuery3(statsADT stats, char * fileName);

#endif