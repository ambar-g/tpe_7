#include <headers.h>

void loadZones(FILE *fp, taxiADT taxi){
    /* Queda por ver qué es mejor para "line": un vector estático o uno dinámico. Para el dataset zones.c la longitud definida es suficiente, pero tal vez habría que preveer el caso de que se agrandara la base de datos. */
    char line[MAXLINE];
    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return;

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {
        bool valid = true;

        char *idStr = strtok(line, ";");
        char *name1 = strtok(NULL, ";");
        char *name2 = strtok(NULL, ";\n");
        
        if (!idStr || !name1 || !name2){
            valid = false;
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

void loadTrips(FILE *fp, taxiADT taxi){
    /* Lee línea por línea el archivo .csv de viajes */
    /* Queda por ver qué es mejor para "line": un vector estático o uno dinámico. Para el dataset zones.c la longitud definida es suficiente, pero tal vez habría que preveer el caso de que se agrandara la base de datos. */
    char line[MAXLINE];
    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return;

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {
        bool valid = true;
        // Deberíamos verificar que los datos del csv sean válidos?
        int *pickup_day = strtok(line, ";");
        int *pickup_month = strtok(NULL, ";");
        int *pickup_year = strtok(NULL, ";");
        int *pickup_hour = strtok(NULL, ";");
        int *pickup_minute = strtok(NULL, ";");
        int *pickup_second = strtok(NULL, ";");
        int *duration_minutes = strtok(NULL, ";");
        int *trip_distance = strtok(NULL, ";");
        float *pu_location_id = strtok(NULL, ";");
        int *do_location_id = strtok(NULL, ";");
        int *payment_type = strtok(NULL, ";");
        bool *has_tips = strtok(NULL, ";");
        bool *has_tolls = strtok(NULL, ";");
        bool *has_extra_charges = strtok(NULL, ";");
        float *fare_amount = strtok(NULL, ";");
        float *total_amount = strtok(NULL, ";");

        char *name2 = strtok(NULL, ";\n");
        
        if (!pickup_day || !pickup_month || !pickup_hour || !pickup_year || !pickup_second || !pickup_minute || !duration_minutes || !trip_distance || !pu_location_id || !do_location_id || !payment_type || !has_tips || !has_tolls || !has_extra_charges || !fare_amount || !total_amount){
            valid = false;
        }

        // falta pasar los argumentos a addTrip para NY y para CHI

        #ifdef NY
            addTrip();
        #endif
        #ifdef CHI
            addTrip();
        #endif
    }
}