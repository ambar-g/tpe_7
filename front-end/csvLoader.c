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
    char line[MAXLINE];
    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return;

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {
        bool valid = true;
        /* Deberíamos verificar que los datos del csv sean válidos? */
        char *pickup_day = strtok(line, ";");
        char *pickup_month = strtok(NULL, ";");
        char *pickup_year = strtok(NULL, ";");
        char *pickup_hour = strtok(NULL, ";");
        char *pickup_minute = strtok(NULL, ";");
        char *pickup_second = strtok(NULL, ";");
        char *duration_minutes = strtok(NULL, ";");
        char *trip_distance = strtok(NULL, ";");
        char *pu_location_id = strtok(NULL, ";");
        char *do_location_id = strtok(NULL, ";");
        char *payment_type = strtok(NULL, ";");
        char *has_tips = strtok(NULL, ";");
        char *has_tolls = strtok(NULL, ";");
        char *has_extra_charges = strtok(NULL, ";");
        char *fare_amount = strtok(NULL, ";");
        char *total_amount = strtok(NULL, ";");
        
        if (!pickup_day || !pickup_month || !pickup_hour || !pickup_year || !pickup_second || !pickup_minute || !duration_minutes || !trip_distance || !pu_location_id || !do_location_id || !payment_type || !has_tips || !has_tolls || !has_extra_charges || !fare_amount || !total_amount){
            valid = false;
        }

        /* Faltan las transformaciones de datos, que varían de acuerdo a la ciudad (ya estoy trabajando en eso) */

        if (valid){
            // falta pasar los argumentos a addTrip para NY y para CHI

            #ifdef NY
                addTrip();
            #endif
            #ifdef CHI
                addTrip();
            #endif
        }
    }
}