#include <headers.h>

#define MAXLINE 1024

/* Carga de datos (tanto para NY como para CHI) */

void loadZones(FILE *fp, taxiADT taxi);

int main(int argc, char *argv[]) {

    /* Creación del sistema de taxis */

    taxiADT taxi = createSystem();

    if (argc != 3) {
        fprintf(stderr, "Error: cantidad incorrecta de argumentos.\n");
        fprintf(stderr, "Uso correcto: %s <trips.csv> <zones.csv>\n", argv[0]);
        return 1;
    }

    FILE *zonesFile = fopen(argv[2], "r");

    if (zonesFile == NULL) {
        fprintf(stderr, "No se pudo abrir el archivo de zonas.\n");
        return 1;
    }

    /* Lectura del archivo */

    loadZones(zonesFile, taxi);

    fclose(zonesFile);

    /* Liberación */

    freeSystem(taxi);

    return 0;
}

void loadZones(FILE *fp, taxiADT taxi){
    /* Queda por ver qué es mejor para "line": un vector estático o uno dinámico. Para el dataset zones.c la longitud definida es suficiente, pero tal vez habría que preveer el caso de que se agrandara la base de datos. */
    char line[MAXLINE];
    int valid = 1;
    /* Descartar encabezado */
    if (!fgets(line, sizeof(line), fp))
        return;

    /* Leer cada línea */
    while (fgets(line, sizeof(line), fp) != NULL) {

        char *idStr = strtok(line, ";");
        char *name1 = strtok(NULL, ";");
        char *name2 = strtok(NULL, ";\n");
        
if (!idStr || !name1 || !name2)
        valid = 0;

    if (valid) {
        int id = atoi(idStr);

#ifdef NYC
        addZone(taxi, id, name1, name2);
#endif

#ifdef CHI
        addZone(taxi, id, name2, name1);
#endif
    }
    }
}