#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define CANT_PROVINCIAS 6
#define MAX_CIUDADES_POR_PROVINCIA 5
#define CANT_VIAJES 300

//  EL FORMATO SERÁ EL DE NYC, DESPUÉS HAGO EL DE CHICAGO

typedef struct
{
    const char* nombre;
    const char* ciudades[MAX_CIUDADES_POR_PROVINCIA];
    int cant_ciudades;
} ProvinciaInfo;

static ProvinciaInfo provincias[CANT_PROVINCIAS] = {
    { "Buenos Aires", { "La Plata", "Mar del Plata", "Bahia Blanca", "Tandil" }, 4 },
    { "Cordoba",      { "Villa Carlos Paz", "Rio Cuarto", "Alta Gracia" }, 3 },
    { "Santa Fe",     { "Rosario Norte", "Rosario Sur", "Rafaela", "Reconquista", "Venado Tuerto" }, 5 },
    { "Mendoza",      { "Godoy Cruz", "Maipu", "Lujan de Cuyo" }, 3 },
    { "Salta",        { "Cafayate", "Oran", "Tartagal", "Rosario de Lerma" }, 4 },
    { "Misiones",     { "Posadas Centro", "Oberá", "Eldorado" }, 3 }
};
//es un pool de lugares, se puede agrandar o cerrar.  los lo equivalentes al formato barrio/zona pero esta vez ciudad/provincia 
//porque no tenía otra idea 
// Una zona real es un par (provincia, ciudad) con su ID


typedef struct
{
    int id;
    const char* provincia;
    const char* ciudad;
} Zona;  //la fila de la zona.csv

static Zona zonas[CANT_PROVINCIAS * MAX_CIUDADES_POR_PROVINCIA + 1];  // +1 para la zona "Outside of NYC"
static int cant_zonas = 0;
static int id_zona_afuera = -1;

static const char* payment_types[] = { "Cash", "Credit card", "Dispute", "Flex Fare trip", "No charge" };  //aunque no se va a usar es importante que lo haga
static const int cant_payment_types = 5;

static const char* payment_types_chi[] = { "Cash", "Credit Card", "Dispute", "Mobile", "No Charge", "Prcard" };  //para chicago
static const int cant_payment_types_chi = 6;

//arma el archivo de forma ordenada.  NO es el caso en el zones real pero no debería afectar en nada el funcionamiento
//las funciones de main están persadas para ordenarlas ellas la data
void armar_zonas(void)
{
    int siguiente_id = 1;

    for (int p = 0; p < CANT_PROVINCIAS; p++)
    {
        for (int c = 0; c < provincias[p].cant_ciudades; c++)
        {
            zonas[cant_zonas].id = siguiente_id;
            zonas[cant_zonas].provincia = provincias[p].nombre;
            zonas[cant_zonas].ciudad = provincias[p].ciudades[c];  //toda la info
            cant_zonas++;
            siguiente_id++;
        }
    }

    // zona centinela: igual que la real (borough="N/A")
    id_zona_afuera = siguiente_id;
    zonas[cant_zonas].id = id_zona_afuera;
    zonas[cant_zonas].provincia = "N/A";
    zonas[cant_zonas].ciudad = "Outside of NYC";  //no tiene sentido pero tiene que leer este mensaje la principal
    cant_zonas++;
}  //en todo caso se puede aleatorizar de forma posterior a su formación con el algoritmo de sorteo de cartas (agarra una por una y las manda a una posciión rand()  )


const char* a_mayusculas(const char* origen)  //esta la usa solo chicago,  es feo pero para eso eso está extra
{
    static char buffer[64];  //tengo 300 buffer y no quiero que choque con otro
    size_t i;
    for (i = 0; origen[i] != '\0' && i < sizeof(buffer) - 1; i++)  //lo lee sin pasarse de tamañano
    {
        buffer[i] = (char)toupper((unsigned char)origen[i]);  
    }
    buffer[i] = '\0';  //cierra el string
    return buffer;
}

void guardar_zonas(const char* nom_archivo)
{
    FILE* archivo = fopen(nom_archivo, "w");
    if (archivo == NULL)
    {
        puts("ERROR AL CREAR EL ARCHIVO DE ZONAS");
        exit(1);
    }

    fputs("location_id;borough;zone\n", archivo);  //el mismo nombre de las columnas 
    for (int i = 0; i < cant_zonas; i++)
    {
        fprintf(archivo, "%d;%s;%s\n", zonas[i].id, zonas[i].provincia, zonas[i].ciudad);   //las mete en el archivo
    }

    fclose(archivo);
}

void guardar_zonas_chi(const char* nom_archivo)  //para chicago
{
    FILE* archivo = fopen(nom_archivo, "w");
    if (archivo == NULL)
    {
        puts("ERROR AL CREAR EL ARCHIVO DE ZONAS CHI");
        exit(1);
    }

    fputs("tractce10;namelsad10;community\n", archivo);
    for (int i = 0; i < cant_zonas; i++)
    {
        if (zonas[i].id == id_zona_afuera)
        {
            fprintf(archivo, "%d;Outside of Chicago;OUTSIDE OF CHICAGO\n", zonas[i].id);
        }
        else
        {
            //ciudad equivalente a zonas.  comunity igual a provincia
            fprintf(archivo, "%d;%s;%s\n", zonas[i].id, zonas[i].ciudad, a_mayusculas(zonas[i].provincia));  
        }
    }

    fclose(archivo);
}


// devuelve un id de zona al azar, evitando o no la zona "afuera" según el flag
int id_zona_random(int permitir_afuera)
{
    int idx;
    do
    {
        idx = rand() % cant_zonas;
    } while (!permitir_afuera && zonas[idx].id == id_zona_afuera);

    return zonas[idx].id;
}

float random_float(float min, float max)  //para los precios,  si una bandera está levantada la vuelvo a llamar para sumarle el extra
{
    float r = (float)rand() / (float)RAND_MAX;  //hago la división como float para que me de un número entre 0 y 1 inclusive /para eso la división con casteo de float
    return min + r * (max - min);  //hace el min por el numero entre 0 y 1 calcuylado precviamente
}

void generar_fecha_random(int* dia, int* mes, int* año)
{
    
    *año = 2000 + rand() % 27;  //todos magic numbers pero no importa
    *mes = 1 + rand() % 12;
    *dia = 1 + rand() % 28;   //no tengo tiempo para hacerlo bien
}

void guardar_viajes(const char* nom_archivo)  //acá si es donde se hace el main
{
    FILE* archivo = fopen(nom_archivo, "w");
    if (archivo == NULL)
    {
        puts("ERROR AL CREAR EL ARCHIVO DE VIAJES");
        exit(1);
    }

    fputs("pickup_day;pickup_month;pickup_year;pickup_hour;pickup_minute;pickup_second;"
          "duration_minutes;trip_distance;pu_location_id;do_location_id;payment_type;"
          "has_tips;has_tolls;has_extra_charges;fare_amount;total_amount\n", archivo);  //gracias a dios por el copiar y pegar

    for (int i = 0; i < CANT_VIAJES; i++)
    {
        int dia, mes, año;
        generar_fecha_random(&dia, &mes, &año);

        int hora = rand() % 24;  //entre 0 y 23 
        int minuto = rand() % 60;
        int segundo = rand() % 60;
        int duracion = 2 + rand() % 89;  //todos magic numbers de vueltas pero bueno
        float distancia = random_float(0.5f, 200.0f);  

        int pu = (rand() % 100 < 5) ? id_zona_afuera : id_zona_random(0);  //hay una pequeña chance que la zona sea afuera, magic numbers por doquier
        int do_ = id_zona_random(1);  // la llegada sí puede ser cualquiera

        const char* pago = payment_types[rand() % cant_payment_types];
        int has_tips = rand() % 2;
        int has_tolls = rand() % 2;
        int has_extra = rand() % 2;

        float fare = random_float(5.0f, 150.0f);
        float extra = (has_tips || has_tolls || has_extra) ? random_float(0.0f, 20.0f) : 0.0f;  //la cantidad de uso que le estoy sacando a ramdom_float es impresionante. ahora si se actualiza el precio
        float total = fare + extra;  //ahí logre 

        fprintf(archivo, "%d;%d;%d;%d;%d;%d;%d;%.2f;%d;%d;%s;%d;%d;%d;%.2f;%.2f\n",
                dia, mes, año, hora, minuto, segundo,
                duracion, distancia, pu, do_, pago,
                has_tips, has_tolls, has_extra, fare, total);  //por fín te escribe toda la linea
    }

    fclose(archivo);
}



// CHI: pickup_day;pickup_month;pickup_year;pickup_hour;pickup_minute;
//      duration_minutes;trip_feet;pickup_census_tract;dropoff_census_tract;fare;
//      has_tips;has_tolls;has_extra_charges;trip_total;payment_type
//      (sin segundos, distancia en pies, flags 'Y'/'N', payment_type al final)
void guardar_viajes_chi(const char* nom_archivo)  //identico al otro pero en el formato adecuado
{
    FILE* archivo = fopen(nom_archivo, "w");
    if (archivo == NULL)
    {
        puts("ERROR AL CREAR EL ARCHIVO DE VIAJES CHI");
        exit(1);
    }

    fputs("pickup_day;pickup_month;pickup_year;pickup_hour;pickup_minute;"
          "duration_minutes;trip_feet;pickup_census_tract;dropoff_census_tract;fare;"
          "has_tips;has_tolls;has_extra_charges;trip_total;payment_type\n", archivo);  //gracias a dios x2 por copy paste

    for (int i = 0; i < CANT_VIAJES; i++)
    {
        int dia, mes, año;
        generar_fecha_random(&dia, &mes, &año);

        int hora = rand() % 24;
        int minuto = rand() % 60;
        int duracion = 2 + rand() % 89;

        float distancia_millas = random_float(0.5f, 200.0f);
        int distancia_pies = (int)(distancia_millas * 5280.0f);  // 1 milla = 5280 pies

        int pu = (rand() % 100 < 5) ? id_zona_afuera : id_zona_random(0);
        int do_ = id_zona_random(1);

        int has_tips = rand() % 2;
        int has_tolls = rand() % 2;
        int has_extra = rand() % 2;
        char c_tips = has_tips ? 'Y' : 'N';  //para meterle los chars en vez de los int
        char c_tolls = has_tolls ? 'Y' : 'N';
        char c_extra = has_extra ? 'Y' : 'N';

        float fare = random_float(5.0f, 150.0f);
        float extra = (has_tips || has_tolls || has_extra) ? random_float(0.0f, 20.0f) : 0.0f;
        float total = fare + extra;

        const char* pago = payment_types_chi[rand() % cant_payment_types_chi];

        fprintf(archivo, "%d;%d;%d;%d;%d;%d;%d;%d;%d;%.2f;%c;%c;%c;%.2f;%s\n",
                dia, mes, año, hora, minuto,
                duracion, distancia_pies, pu, do_, fare,
                c_tips, c_tolls, c_extra, total, pago);  //por suerte las funciones eran casi iguales
    }

    fclose(archivo);
}

int main(void)
{
    srand(30);  // a la semilla le meto cualquier cosa, o el time(NULL).  por las dudas si quiero alguna distribución es específico

    armar_zonas();  //carga todo en la memoria lo de las zonas
    guardar_zonas("zonesNYC.csv");
    guardar_viajes("tripsNYC.csv");  //solo tiene una linea cargada en la memoria a la vez

    guardar_zonas_chi("zonesCHI.csv");     // bienvenido chicago al mundo
    guardar_viajes_chi("tripsCHI.csv");    


    printf("Zonas generadas: %d (incluye la zona 'Outside of NYC', id=%d)\n", cant_zonas, id_zona_afuera);
    printf("Hizo todo correctamente, se generaron: %d viajes\n", CANT_VIAJES);

    return 0;
}
