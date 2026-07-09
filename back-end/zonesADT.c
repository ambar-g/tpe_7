#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "zonesADT.h"

#define BLOCK   50
#define ERROR   0
#define OK   1

#define DIM_BOROUGH 23
#define ZONES_COUNT 46

typedef struct {

    int id;
    char borough[DIM_BOROUGH];
    char name[ZONES_COUNT];

} Zone;

struct zonesCDT {

    Zone * zones;
    size_t zoneDim;
    size_t zoneCap;
    char * isOutside;

};

zonesADT newZones(const char * isOutside){
    zonesADT new = malloc(sizeof(struct zonesCDT));
    if(new == NULL){
        return NULL;
    }
    new->zones = NULL;
    new->zoneDim = 0;
    new->zoneCap = 0;
    new->isOutside = strdup(isOutside);
    return new;
}

void freeZones(zonesADT z){
    if(z == NULL) return;
    free(z->zones);
    free(z->isOutside);
    free(z);
}

int addZone(zonesADT z, int id, const char * name, const char * borough){
    // Primero verifico si necesitamos más espacio
    if(z->zoneDim == z->zoneCap){
        z->zoneCap += BLOCK;

        Zone * aux = realloc(z->zones, z->zoneCap * sizeof(Zone));

        if(aux == NULL){
            return ERROR;
        }
        z->zones = aux;
    }
    // Agrego una nueva zona al vector de zonas
    z->zones[z->zoneDim].id = id;
    strcpy(z->zones[z->zoneDim].borough, borough);
    strcpy(z->zones[z->zoneDim].name, name);
    z->zoneDim++;

    return OK;
}

// static void sortZones(zonesADT z){
    
// }

// void finalizeZones(zonesADT z){

// }

// static findZone(zonesADT z, int id){

// }

// ZoneData getZoneData(zonesADT z, int id){

// }