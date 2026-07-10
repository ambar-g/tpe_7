#include <stdlib.h>
#include <string.h>
#include "zonesADT.h"

#include "common.h"

#define BLOCK   50

typedef struct {

    int id;
    char borough[BOROUGH_DIM];
    char name[ZONE_DIM];

} Zone;

struct zonesCDT {

    Zone * zones;
    size_t zoneDim;
    size_t zoneCap;
    char * outside;
    int finalized;

};

zonesADT newZones(const char * outside){
    zonesADT new = malloc(sizeof(struct zonesCDT));
    if(new == NULL){
        return NULL;
    }
    new->zones = NULL;
    new->zoneDim = 0;
    new->zoneCap = 0;
    new->outside = strdup(outside);
    new->finalized = FALSE;
    return new;
}

void freeZones(zonesADT z){
    if(z == NULL) return;
    free(z->zones);
    free(z->outside);
    free(z);
}

int addZone(zonesADT z, int id, const char * name, const char * borough){
    if(z->finalized){
        return ERROR;
    }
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

static int cmpZoneById(const Zone z1, const Zone z2){
    return z1.id - z2.id;
}

// función "wrapper" para adaptar los parámetros
static int cmpZoneByIdWrapper(const void *a, const void *b){
    const Zone *z1 = a;
    const Zone *z2 = b;

    return cmpZoneById(*z1, *z2);
}

void finalizeZones(zonesADT z){
    z->finalized = TRUE;
    qsort(z->zones, z->zoneDim, sizeof(Zone), cmpZoneByIdWrapper);
}

static int cmpZoneKeyWrapper(const void *key, const void *elem){
    int id = *(const int *)key;
    const Zone *z = elem;

    if (id < z->id)
        return -1;
    if (id > z->id)
        return 1;
    return 0;
}

/* Usa búsqueda binaria para encontrar la zona con el id dado. Si lo encuentra, retorna 1 y deja la dirección de la zona en dest. Si ese id no es válido, retorna 0 */
static Zone * findZone(zonesADT z, int id){
    return bsearch(&id, z->zones, z->zoneDim, sizeof(Zone), cmpZoneKeyWrapper);
}

int getZoneData(zonesADT z, int id, ZoneData * target){
    Zone * dest = findZone(z, id);
    if(dest == NULL){
        return ERROR;
    } else{
        strcpy(target->name, dest->name);
        strcpy(target->borough, dest->borough);
        target->insideCity = (strcmp(target->name, z->outside) != 0);
    }
    return OK;
}