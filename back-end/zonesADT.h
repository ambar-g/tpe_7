#ifndef __zonesADT_h__
#define __zonesADT_h__

#define BOROUGH_DIM 23
#define ZONE_DIM 46

typedef struct zonesCDT * zonesADT;

/* Funciones básicas */
/*-------------------*/

/* Crea un nuevo zonesADT. Recibe outside, un string que representa cuando una zona está fuera de la ciudad */
zonesADT newZones(const char * outside);

/* Libera el zonesADT */
void freeZones(zonesADT z);

/* Manejo y acceso de datos */
/*-------------------------*/

/* Crea una nueva zona con los parámetros dados y la guarda en el sistema. Retorna 0 si falta espacio en memeoria o si las zonas ya están finalizadas, 1 si no hubo errores */
int addZone(zonesADT z, int id, const char * name, const char * borough);

typedef struct{

    const char borough[BOROUGH_DIM];
    const char name[ZONE_DIM];
    int insideCity;

} ZoneData;

/* Termina la carga de zonas y prepara el ADT para consultas. Una vez llamada esta función no se pueden agregar más zonas */
void finalizeZones(zonesADT z);

/* Dado el ID de una zona, retorna 1 si existe y copia su información en target. Si no existe retorna 0 y no modifica target */
int getZoneData(zonesADT z, int id, ZoneData * target);

#endif