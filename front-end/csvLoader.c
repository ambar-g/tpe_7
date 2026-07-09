#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

#include "zonesADT.h"
#include "statsADT.h"
#include "csvLoader.h"

#define ERROR   1
#define OK  0

#define MAXLINE 1024
#define MAX_FIELDS 3

int loadZones(FILE *fp, zonesADT zones, Idx cols)
{
    char line[MAXLINE];

    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return ERROR;

    char *fields[MAX_FIELDS];

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {

        fields[0] = strtok(line, ";");
        fields[1] = strtok(NULL, ";");
        fields[2] = strtok(NULL, ";\n");
        
        if (fields[0] == NULL || fields[1] == NULL || fields[2] == NULL){

            fprintf(stderr, "Línea inválida.\n");

        } else{

            int id = atoi(fields[cols[ID_COL]]);
            int ok = addZone(zones, id, fields[cols[NAME_COL]], fields[cols[BOROUGH_COL]]);
            if(!ok) return ERROR; // error de memoria
        }
    }
}

int loadTrips(FILE *fp, statsADT stats);