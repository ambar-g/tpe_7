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

zonesADT createSystem(char * isOutside){
    zonesADT new = malloc(sizeof(struct taxiCDT));
    if(new == NULL){
        return NULL;
    }
    new->zones = NULL;
    new->zoneDim = 0;
    new->zoneCap = 0;
    new->isOutside = strdup(isOutside);
    return new;
}

void freeSystem(zonesADT ts){
    if(ts == NULL) return;
    free(ts->zones);
    free(ts->isOutside);
    free(ts);
}

int addZone(zonesADT ts, int id, const char * name, const char * borough){
    // Primero verifico si necesitamos más espacio
    if(ts->zoneDim == ts->zoneCap){
        ts->zoneCap += BLOCK;

        Zone * aux = realloc(ts->zones, ts->zoneCap * sizeof(Zone));

        if(aux == NULL){
            return ERROR;
        }
        ts->zones = aux;
    }
    // Agrego una nueva zona al vector de zonas
    ts->zones[ts->zoneDim].id = id;
    strcpy(ts->zones[ts->zoneDim].borough, borough);
    strcpy(ts->zones[ts->zoneDim].name, name);
    ts->zoneDim++;

    return OK;
}

static void sortZones(zonesADT zones){
    
}

void finalizeZones(zonesADT zones){

}

static findZone(zonesADT zones, int id){

}

ZoneData getZoneData(zonesADT zones, int id){

}