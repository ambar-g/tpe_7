#include "headers.h"
#include "zonesADT.h"

#define EXPECTED_ARGS   3

#define ERROR   1
#define OK  0

int main(int argc, char *argv[]) {

    int idx[2];

#ifdef NYC  //TODO: Cargar los indices correctos según cada csv.
    int idx[0]=1;
    int idx[1]=2;
    char * outside = "N/A";
#elif CHI
    int idx[0]=1;
    int idx[1]=2;
    char * outside = "OUTSIDE OF CHICAGO";
#endif

    /* Creación del sistema de taxis */

    zonesADT zones = newZones(outside);

    if (argc != EXPECTED_ARGS) {
        fprintf(stderr, "Error: cantidad incorrecta de argumentos.\n");
        fprintf(stderr, "Uso correcto: %s <trips.csv> <zones.csv>\n", argv[0]);
        return ERROR;
    }

    FILE *zonesFile = fopen(argv[2], "r");

    if (zonesFile == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo de zonas.\n");
        return ERROR;
    }

    /* Lectura del archivo */

    loadZones(zonesFile, zones, idx);

    fclose(zonesFile);

    /* Procesamiento del archivo trips */

    FILE *tripsFile = fopen(argv[1], "r");

    if (tripsFile == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo de viajes.\n");
        return ERROR;
    }

    processTrips(tripsFile, zones);

    /* Liberación */

    freeZones(zones);

    return OK;
}