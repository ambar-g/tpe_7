#ifndef __zonesADT_h__
#define __zonesADT_h__

typedef struct zonesCDT * zonesADT;

/* Funciones básicas */
/*-------------------*/

/* Crea un nuevo zonesADT. Recibe isOutside, un string que representa cuando una zona está fuera de la ciudad */
zonesADT newZones(const char * isOutside);

/* Libera el zonesADT */
void freeZones(zonesADT z);

/* Manejo y acceso de datos */
/*-------------------------*/

/* Crea una nueva zona con los parámetros dados y la guarda en el sistema. Devuelve 0 si falta espacio en memeoria, 1 si no hubo errores */
int addZone(zonesADT z, int id, const char * name, const char * borough);

typedef struct{

    const char * borough;
    const char * name;
    int insideCity;

} ZoneData;

/* Termina la carga de zonas y prepara el ADT para consultas. Una vez llamada esta función no se pueden agregar más zonas */
void finalizeZones(zonesADT z);

/* Dado el ID de una zona, devuelve información sobre la misma. Se asume que la carga de zonas ya ha terminado */
ZoneData getZoneData(zonesADT z, int id);

#endif