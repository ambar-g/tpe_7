#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "csvLoader.h"

void loadZones(FILE *fp, taxiADT taxi){
    /* Queda por ver qué es mejor para "line": un vector estático o uno dinámico. Para el dataset zones.c la longitud definida es suficiente, pero tal vez habría que preveer el caso de que se agrandara la base de datos. */
    char line[MAXLINE];
    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return;

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {
        int valid = 1;

        char *idStr = strtok(line, ";");
        char *name1 = strtok(NULL, ";");
        char *name2 = strtok(NULL, ";\n");
        
        if (!idStr || !name1 || !name2){
            valid = 0;
        }

        if (valid) {
        int id = atoi(idStr);

#ifdef NYC
        addZone(taxi, id, name1, name2, "N/A");
#elif CHI
        addZone(taxi, id, name2, name1, "OUTSIDE OF CHICAGO");
#endif
        }
    }
}

void processTrips(FILE *fp, taxiADT taxi){
    /* Lee línea por línea el archivo .csv de viajes */
}