#ifndef __zonesADT_h__
#define __zonesADT_h__

typedef struct zonesCDT * zonesADT;

/* Funciones básicas */
/*-------------------*/

/* Crea un nuevo zonesADT. Recibe isOutside, un string que representa cuando una zona está fuera de la ciudad */
zonesADT newZones(const char * isOutside);

/* Libera el zonesADT */
void freeZones(zonesADT zones);

/* Manejo y acceso de datos */
/*-------------------------*/

/* Crea una nueva zona con los parámetros dados y la guarda en el sistema */
int addZone(zonesADT zones, int id, const char * name, const char * borough);

typedef struct{

    const char * borough;
    const char * name;
    int insideCity;

} ZoneData;

/* Termina la carga de zonas y prepara el ADT para consultas. Una vez llamada esta función no se pueden agregar más zonas */
void finalizeZones(zonesADT zones);

/* Dado el ID de una zona, devuelve información sobre la misma. Se asume que la carga de zonas ya ha terminado */
ZoneData getZoneData(zonesADT zones, int id);