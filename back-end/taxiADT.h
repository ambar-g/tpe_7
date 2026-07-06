#ifndef __taxiADT_h__
#define __taxiADT_h__

#include <stddef.h>
#include <stdlib.h>

typedef struct taxiCDT * taxiADT;

/* Funciones básicas (creación y liberación) */

// Crea e inicializa el sistema en memoria
taxiADT createSystem(void);

// Libera la memoria asignada
void freeSystem(taxiADT ts);

/* Funciones de carga de datos */

// Agrega una zona al sistema (se lee desde zonesNYC.csv y zonesCHI.csv)
// Retorna un código de error si falló el realloc interno
int addZone(taxiADT ts, size_t id, const char * name, const char * borough);

// // Agrega un viaje al sistema (se lee desde tripsNYC.csv y tripsCHI.csv)
// // Si la zona de inicio o fin no existe en el sistema, debe ignorar el viaje
// int addTrip(taxiADT ts, int hour, double distance, size_t puId, size_t doId, 
//             int hasTips, int hasTolls, int hasExtra, double totalAmount, 
//             const char * dateStr);


/* Funciones de iteración */

#endif