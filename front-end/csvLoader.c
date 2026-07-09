#include <headers.h>

#define ERROR   1
#define OK  0

#define MAXLINE 1024
#define MAX_FIELDS 3

int loadZones(FILE *fp, zonesADT zones, Idx cols[])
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

    finalizeZones(zones);

    return OK;
}

void loadTrips(FILE *fp, statsADT stats){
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

        bool valid = pickup_day && pickup_month && pickup_hour &&
             pickup_year && pickup_second && pickup_minute &&
             duration_minutes && trip_distance &&
             pu_location_id && do_location_id &&
             payment_type && has_tips &&
             has_tolls && has_extra_charges &&
             fare_amount && total_amount;

        /* Faltan las transformaciones de datos, que varían de acuerdo a la ciudad (ya estoy trabajando en eso) */
        
        int p_day = atoi(pickup_day);
        int p_month = atoi(pickup_month);
        int p_year = atoi(pickup_year);
        int p_hour = atoi(pickup_hour);
        int p_min = atoi(pickup_minute);
        int d_minutes = atoi(duration_minutes);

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