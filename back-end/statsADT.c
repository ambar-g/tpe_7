#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#include "statsADT.h"
#include "zonesADT.h"
#include "common.h"

#define INITIAL_CAP    16
#define NOT_FOUND      -1

#define HOURS_COUNT  24

/* ESTRUCTURAS DE LAS QUERIES */
/* Query 1 */

typedef struct dropOffInfo{

    char * doName;   //nombre de cada celda
    size_t trips;  //cantida de viajes para determinada salida y llegada

} doZone;

typedef struct pickUpInfo{

    char * puName;  //nombre de cada elemento
    doZone* doVec;  //el vector que guarda a vec_strings
    size_t doDim;
    size_t doCap;

} puZone;  //esta es una sola celda

struct query1{

    puZone* puVec;
    size_t puDim;
    size_t puCap;

};

typedef struct query1 * TQuery1;

/* Query 2 */

struct tripInfo
{
    char * dropOffZone;
    int day;
    int month;
    int year;
    int hour;
    int minute;
    int second;  // DD/MM/YYYY HH:MM:SS)
};

typedef struct longTripInfo
{
    char* pickUpZone;  //por donde se ordena
    struct tripInfo data;  //todo lo que no se va a comparar
    float maxMiles;
} longTrip; //se tiene que buscar por "salida"


struct query2{

    longTrip * longTripVec;   //vector dinámico de los struct viaje_largo
    size_t longTripDim;
    size_t longTripCap;

};

typedef struct query2 * TQuery2;

/* Query 3 */

typedef struct trips
{
    double totalSum;
    size_t totalTrips;

} AverageData;

typedef struct hour
{
    AverageData tips;
    AverageData tolls;
    AverageData extra;

} HourStats;

typedef struct boroughInfo
{
    char * boroughName;  //el nombre del barrio 
    HourStats hours[HOURS_COUNT];  //la poscicion ya te dice la hora

} Borough;

struct query3
{
    Borough* boroughVec;  //vector de pares barrio / vec_horarios
    size_t boroughDim;
    size_t boroughCap;
};

typedef struct query3 * TQuery3;

/* ESTRUCTURA DEL ADT */
struct statsCDT{
    
    zonesADT zones;

    TQuery1 q1;  //la estructura del query 1
    TQuery2 q2;  //la estructura del query 2
    TQuery3 q3;  //la estructura del query 3

};

/* FUNCIONES DE LAS QUERIES */
/* Query 1 */

static TQuery1 initQuery1(void)
{
    TQuery1 new = calloc(1, sizeof(struct query1));
    if (new == NULL)
    {
        return NULL;
    }
    return new;
} 

static int findPickUp(TQuery1 q1, char * name, int * idx)  //devuelve el indice donde se encontró o si no lo hizo devuelve -1 y por indice donde debería estar 
{   //de forma binaria busca a elem en el string
    if(q1->puDim == 0){
        *idx = 0;
        return NOT_FOUND;
    }
    int left = 0, right = q1->puDim - 1;
    while (left <= right)
    {
        int mid = (left+right)/2;
        int cmp = strcmp(name,q1->puVec[mid].puName);
        if (cmp == 0)
        {
            return mid;  //se encontró
        }
        if (cmp < 0)
        {
            right = mid - 1;  //reajusto los límites
        }
        else //comp > 0
        {
            left = mid + 1;
        }
    }
    //esto es que faló y dbería ir en una posición "intermedia",  indice devuelve donde debería estar
    //  y por extensión determina que los indices que siguen deben desplazarse uno a la deracha
    *idx = left;
    return -1; 
} //fijarse si devuelve o no -1, en base a eso llamar a addPickUp

static int addPickUp(TQuery1 q1, char * name, int idx)
{
    //en caso de ser nescesario amplia el vector (duplica su tamaño actual)
    // deplaza todos los elementos un nodo a la derecha y inserta al elemento
    if (q1->puDim == q1->puCap) //hay que ampliar, lo duplico
    {
        size_t newCap;
        if (q1->puCap == 0)
        {
            newCap = INITIAL_CAP;  //le da su primer valor
        }
        else
        {
            newCap = q1->puCap * 2;
        }
        puZone * aux = realloc(q1->puVec, newCap * sizeof(puZone));//ya se actualizo la dim,duplica el tamaño alocado
        if (aux == NULL){
            return ERROR; // error por falta de memoria
        }
        q1->puCap = newCap;
        q1->puVec = aux;
    }

    for (int i = q1->puDim; i > idx; i--)
    {
        q1->puVec[i] = q1->puVec[i - 1];  //mueve todo un lugar a la derecha
    }
    q1->puVec[idx].puName = strdup(name);  //pone en la posición prescisa
    q1->puVec[idx].doVec = NULL;
    q1->puVec[idx].doDim = 0;
    q1->puVec[idx].doCap = 0;
    
    q1->puDim++;
    return OK;
} 

static int findDropOff(puZone * puVec, char * name, int * idx) //devuelve 1 si lo encontró (y suma al contador),  -1 si no y por indice donde lo debería encontrar
{
    if(puVec->doDim == 0){
        *idx = 0;
        return NOT_FOUND;
    }
    int left = 0, right = puVec->doDim - 1;

    while (left <= right)
    {
        int mid = (left + right) / 2;
        int cmp = strcmp(name,puVec->doVec[mid].doName);

        if (cmp == 0)  //se encontró, hay que sumarle al contador
        {
            puVec->doVec[mid].trips++;
            return 1;   
        }

        if (cmp < 0 )  //esta en la primera mitad 
        {
            right = mid - 1;  //ajusto limite superior
        }
        else  //comp > 0
        {
            left = mid + 1;
        }
    }
    //significa que no lo encontró.  hay que pasar por argumento donde debería de estar
    *idx = left;  //donde debería de estar
    return NOT_FOUND;
} 

static int addDropOff(puZone * puVec,char * name, int idx)
{   //funcionalmente indéntica al de la inserción principal

    if (puVec->doDim == puVec->doCap)
    {
        size_t newCap;
        if (puVec->doCap == 0)  //hay que inicializarlo
        {
            newCap = INITIAL_CAP; 
        }
        else
        {
            newCap = puVec->doCap * 2;  //la multiplico por dos
        }
        doZone * aux = realloc(puVec->doVec, newCap * sizeof(doZone));  //recién ahora caigo en lo tonto que es el nombre vec_strings, sorry, lo corrijo después
        if (aux == NULL){
            return ERROR; // error por falta de memoria
        }
        puVec->doCap = newCap;
        puVec->doVec = aux;
    }  //ya ahora si puedo insertar tranquilo

    
    for (int i = puVec->doDim; i > idx; i--)
    {
        puVec->doVec[i] = puVec->doVec[i - 1];
    }  //ya ahora se copio la información, falta insertar al nuevo elemento

    //falta copiar la info nomás
    puVec->doVec[idx].doName = strdup(name);
    puVec->doVec[idx].trips = 1;  //es el primer viaje
    puVec->doDim++;

    return OK;  //copiado hecho
}

static void doQuery1(TQuery1 q1, char * pickUpZone, char * dropOffZone)  //le llegan el lugar de salida y de llegada y lo guarda en un super_vec_string
{
    int idx;
    int num1 = findPickUp(q1, pickUpZone, &idx);
    if (num1 == -1)  //hay que crear un nodo nuevo si es == -1
    {
        addPickUp(q1, pickUpZone, idx);  //inserta al elemento
        num1 = idx; 
    }
    //ya ahora num1 me dice a que celda principal pertenece

    //ahora hay que sumarlo a la estructura secundaria
    int num2 = findDropOff( &q1->puVec[num1], dropOffZone, &idx);  //ya acá o le suma o crea a la vec_string nuevo (nueva combinación)
    if (num2 == -1)  //hay que ampliar la sub_:estructura
    {
        addDropOff(&q1->puVec[num1], dropOffZone, idx);
    }

    return;
}


static void freeQuery1(TQuery1 q1)
{
    if (q1 == NULL){
        return;
    }

    for(size_t i = 0; i < q1->puDim; i++)
    {
        for (size_t j = 0; j < q1->puVec[i].doDim; j++)
        {
            free(q1->puVec[i].doVec[j].doName);  //libera todos los nombres

        }
        free(q1->puVec[i].doVec);  //libera al sub_vector
        free(q1->puVec[i].puName);  //Libera el espacio del nombre


    }
    free(q1->puVec);
    free(q1);
}

/* Query 2 */

static TQuery2 initQuery2(void)
{   
    TQuery2 new = calloc(1, sizeof(struct query2));
    if (new == NULL)
    {
        return NULL;
    }
    return new;  //todo en 0/NULL
}

static int findLongTrip(TQuery2 q2, char * name, int * idx)  //la misma función, devuelve el indice o -1 (y el real por argumento)
{
    if(q2->longTripDim == 0){
        *idx = 0;
        return NOT_FOUND;
    }
    int left = 0, right=q2->longTripDim - 1;
    while(left <= right)
    {
        int mid = (left + right) / 2;
        int cmp = strcmp(name,q2->longTripVec[mid].pickUpZone);

        if (cmp == 0)
        {
            return mid;  //se encontró
        }

        if (cmp < 0)  //está en la mitad inferior
        {
            right = mid - 1;
        }

        else  //comp > 0 , está en la mitad derecha
        {
            left = mid + 1;
        }

    }
    *idx = left;  //es acá donde hay que expandir,  igual la funcion de añadir va a ser un poco distinta
    return NOT_FOUND;
}

static int addNewTrip(TQuery2 q2, char * name, int idx, struct tripInfo * data, float maxMiles)
{   //crea el nodo, y le copia toda la data.
    if (q2->longTripDim == q2->longTripCap)
    {
        size_t newCap;
        if (q2->longTripCap == 0)
        {
            newCap = INITIAL_CAP;  //lo empieza
        }
        else
        {
            newCap = 2 * q2->longTripCap;  // lo duplica para hacerlo rápido
        }
        longTrip * aux = realloc(q2->longTripVec, newCap * sizeof(longTrip));
        if (aux == NULL){
            return ERROR;
        }
        q2->longTripCap = newCap;
        q2->longTripVec = aux;
        //ya ahora puedo acceder tranquilo
    }

    for (int i = q2->longTripDim; i > idx; i--)
    {
        q2->longTripVec[i] = q2->longTripVec[i - 1];  //los muevo todos para dejar indice libre
    }
    q2->longTripVec[idx].data =* data;  //para hacerlo de facil lectura
    q2->longTripVec[idx].data.dropOffZone = strdup(data->dropOffZone);  //para que tenga su propio espacio de memoria
    q2->longTripVec[idx].pickUpZone = strdup(name);
    q2->longTripVec[idx].maxMiles = maxMiles;  //le metí toda la info
    q2->longTripDim++;

    return OK;
}

static int compareDates(struct tripInfo * data1, struct tripInfo * data2) //devuelve 0 si la fecha de data1 es menor o igual que el de data2, 1 en caso contrario
{
    if(data1->year != data2->year){ 
        return data1->year > data2->year;
    }
    if(data1->month != data2->month){
        return data1->month > data2->month;
    }
    if(data1->day != data2->day){
        return data1->day > data2->day;
    }
    if(data1->hour != data2->hour){
        return data1->hour > data2->hour;
    }
    if(data1->minute != data2->minute){
        return data1->minute > data2->minute;
    }
    // Finalmente, si llegamos acá todo lo demás era igual. Entonces, desempata con los segundos
    return data1->second > data2->second;
}

static int compareTrips(TQuery2 q2, int idx, struct tripInfo * data, float miles)
{   //se llama a expandir o comparar, acá se actualiza (o no) la dist_maxima y la info
    if (q2->longTripVec[idx].maxMiles == miles)
    // si la cantidad de millas es igual, hay que comparar por fecha y agarrar al mas reciente
    {
        return compareDates(& (q2->longTripVec[idx].data), data);
    }
    return q2->longTripVec[idx].maxMiles < miles; // si no, simplemente me fijo si miles es mayor a maxMiles o no
}

// Obs: se podría hacer que devuelva int, 1 cuando actualiza y 0 si no
static void doQuery2(TQuery2 q2, char * name, struct tripInfo * data, float miles)  //busca añadir o modificar un elemento
{
    int idx;
    int num = findLongTrip(q2, name, &idx);

    if (num == NOT_FOUND)  //hay que expandir
    {
        addNewTrip(q2, name, idx, data, miles);  //acá expande y lo inserta de una
    }
    else  //con comparar me fijo si hay que ponerlo
    {
        if(compareTrips(q2, num, data, miles))
        // si me devuelve 1, reemplazo
        {
            free(q2->longTripVec[num].data.dropOffZone); 
            q2->longTripVec[num].data = *data;  //la copio directamente, hago dos pasadas por llegada pero con tal de hacerlo legible la dejo pasar
            q2->longTripVec[num].data.dropOffZone = strdup(data->dropOffZone);
            q2->longTripVec[num].maxMiles = miles;
        } 
    } 
}

static void freeQuery2(TQuery2 q2)
{
    if (q2 == NULL) return;

    for (size_t i = 0; i < q2->longTripDim; i++)
    {
        longTrip* temp = &q2->longTripVec[i];
        free(temp->pickUpZone);
        free(temp->data.dropOffZone);
        
    }
    free(q2->longTripVec);
    free(q2);
}

/* Query 3 */

static TQuery3 initQuery3(void)
{   //iniciliza la estructura
    TQuery3 new = calloc(1, sizeof(struct query3));
    if (new == NULL)
    {
        return NULL;
    }
    return new;
}

static int findBorough(TQuery3 q3, char * borough, int * idx)  //devuelve el índice o sino -1 si es que hay que ampliar
{   
    if(q3->boroughDim == 0){
        *idx = 0;
        return NOT_FOUND;
    }
    int left = 0, right = q3->boroughDim - 1;

    while (left <= right)
    {   
        int mid = (left + right) / 2;
        int cmp = strcmp(borough,q3->boroughVec[mid].boroughName);
        if (cmp == 0)
        {
            //se encontró
            return mid;
        }
        if (cmp < 0)  //hay que pasar la mitad inferior
        {
            right = mid - 1;
        }
        else  //hay que pasar la derecha superior
        {
            left = mid + 1;
        }

    }//no está dentro, paso su ubicación por indice
    *idx = left;  //este es el índice al cual hay que añadirle y desplazar todo el resto a la derecha
    return NOT_FOUND;
}

static int addBorough(TQuery3 q3, char * borough, int idx)
{
    if (q3->boroughDim == q3->boroughCap)
    {
        size_t newCap;
        if (q3->boroughCap == 0)
        {
            newCap = INITIAL_CAP; }
        else
        {
            newCap = q3->boroughCap * 2;  //duplica la memoria alocada
        }
        Borough * aux = realloc(q3->boroughVec, newCap * sizeof(Borough));
        if (aux == NULL){
            return ERROR;
        }
        q3->boroughCap = newCap;
        q3->boroughVec = aux;
    }  //ya hay memoria, ahora hay que deplazar todo uno a la derecha
    for (int i = q3->boroughDim; i > idx; i--)
    {
        q3->boroughVec[i] = q3->boroughVec[i - 1];  //deplazo todo uno a la derecha abriendo el espacio "indice"
    }
    q3->boroughVec[idx].boroughName = strdup(borough);   
    HourStats empty = {0};  //trucaso que encontré para evitar hacer todo manualmente y hacer un quilombo de código,  setea todo en cero
    for (size_t j = 0; j < HOURS_COUNT; j++)  // 24 celdas horarias con todo inicializado en 0
    {
        q3->boroughVec[idx].hours[j] = empty;
    }
    q3->boroughDim++;
    return OK;
}

static void doQuery3(TQuery3 q3, char * borough, int hour, int hasTips, int hasTolls, int hasExtraCharges, double total)  //el contenido a buscar/añadir y las tres banderas
{
    //viaje ya está registrado,  hay que sumarle nomas ahora
    int idx, num;
    num = findBorough(q3, borough, &idx);
    if (num == NOT_FOUND)
    {   //hay que ampliar
        addBorough(q3, borough, idx);
        num = idx;
    }

    //ahora vienen las sumas
    if (hasTips)
    {
        q3->boroughVec[num].hours[hour].tips.totalSum += total;
        q3->boroughVec[num].hours[hour].tips.totalTrips++;
    }
    if (hasTolls)
    {
        q3->boroughVec[num].hours[hour].tolls.totalSum += total;
        q3->boroughVec[num].hours[hour].tolls.totalTrips++;
    }
    if (hasExtraCharges)
    {
        q3->boroughVec[num].hours[hour].extra.totalSum += total;
        q3->boroughVec[num].hours[hour].extra.totalTrips++;
    }
    return;
}

static void freeQuery3(TQuery3 q3)
{
    if (q3 == NULL)
    {
        return;
    }
    for (size_t i = 0; i < q3->boroughDim; i++)
    {
        free(q3->boroughVec[i].boroughName);
    }
    free(q3->boroughVec);
    free(q3);
    return;
}

/* FUNCIONES DEL ADT */
statsADT newStats(zonesADT zones)
{
    statsADT new = malloc(sizeof(struct statsCDT));
    if (new == NULL)
    {
        return NULL;
    }
    new->q1=initQuery1(); //inicializa las tres queries que van a ir en paralelo
    new->q2=initQuery2();
    new->q3=initQuery3();
    new->zones = zones;
    return new;
}

void freeStats(statsADT stats)
{
    freeQuery1(stats->q1);
    freeQuery2(stats->q2);
    freeQuery3(stats->q3);
    free(stats);  //que se libere a si mismo
}

int addTrip(statsADT stats, TripData trip)
{
    ZoneData pickupPoint;
    ZoneData dropOffPoint;

    int pick = getZoneData(stats->zones, trip.pickup, &pickupPoint);
    int drop = getZoneData(stats->zones, trip.dropoff, &dropOffPoint);

    if (!pick || !drop){ // Si alguna de las zonas no existe, error
        return ERROR;
    }
    /* Llamamos a la query 1 */
    doQuery1(stats->q1, pickupPoint.name, dropOffPoint.name);

    struct tripInfo temp;

    temp.dropOffZone = dropOffPoint.name;
    temp.day = trip.day;
    temp.month = trip.month;
    temp.year = trip.year;
    temp.hour = trip.hour;
    temp.minute = trip.minute;
    temp.second = trip.second;

    /* Llamamos a la query 2 y a la query 3 */
    if (pickupPoint.insideCity) // Solo si están dentro de la ciudad
    {
        doQuery2(stats->q2, pickupPoint.name, &temp, trip.miles);
        doQuery3(stats->q3, pickupPoint.borough, trip.hour, trip.hasTips, trip.hasTolls, trip.hasExtra, trip.total);
    }

    return OK;
}

static int validIdx(int idx, int maxDim){
    return (idx < maxDim && idx >= 0);
}

size_t getPickUpCount(statsADT stats){
    return stats->q1->puDim;
}

size_t getDropOffCount(statsADT stats, int pickUpPos){
    if(!validIdx(pickUpPos, stats->q1->puDim)){
        return 0;
    }
    return stats->q1->puVec[pickUpPos].doDim;
}

int getQuery1Row(statsADT stats, int pickUpPos, int dropOffPos, Query1Row * row){
    if(!validIdx(pickUpPos, stats->q1->puDim) || !validIdx(dropOffPos, stats->q1->puVec[pickUpPos].doDim)){
        return ERROR;
    }
    row->pickUpZone = stats->q1->puVec[pickUpPos].puName;
    row->dropOffZone = stats->q1->puVec[pickUpPos].doVec[dropOffPos].doName;
    row->totalTrips = stats->q1->puVec[pickUpPos].doVec[dropOffPos].trips;
    return OK;
}

size_t getLongestTripsCount(statsADT stats){
    return stats->q2->longTripDim;
}

int getQuery2Row(statsADT stats, int longestTripPos, Query2Row * row){
    if(!validIdx(longestTripPos, stats->q2->longTripDim)){
        return ERROR;
    }
    row->pickUpZone = stats->q2->longTripVec[longestTripPos].pickUpZone;
    row->dropOffZone = stats->q2->longTripVec[longestTripPos].data.dropOffZone;
    row->year = stats->q2->longTripVec[longestTripPos].data.year;
    row->month = stats->q2->longTripVec[longestTripPos].data.month;
    row->day = stats->q2->longTripVec[longestTripPos].data.day;
    row->hour = stats->q2->longTripVec[longestTripPos].data.hour;
    row->minute = stats->q2->longTripVec[longestTripPos].data.minute;
    row->second = stats->q2->longTripVec[longestTripPos].data.second;
    row->miles = floor(stats->q2->longTripVec[longestTripPos].maxMiles * 100) / 100;
    return OK;
}

size_t getBoroughCount(statsADT stats){
    return stats->q3->boroughDim;
}

static double avgTruncated(double sum, size_t qty){
    return floor(100 * sum / qty) / 100;
}

int getQuery3Row(statsADT stats, int boroughPos, int hour, Query3Row * row){
    if(!validIdx(boroughPos, stats->q3->boroughDim)){
        return ERROR;
    }
    row->pickUpBorough = stats->q3->boroughVec[boroughPos].boroughName;
    row->hour = hour;
    if(stats->q3->boroughVec[boroughPos].hours[hour].tips.totalTrips == 0){
        row->tips.hasData = FALSE;
        row->tips.average = 0;
    } else{
        row->tips.hasData = TRUE;
        row->tips.average = avgTruncated(stats->q3->boroughVec[boroughPos].hours[hour].tips.totalSum, stats->q3->boroughVec[boroughPos].hours[hour].tips.totalTrips);
    }
    if(stats->q3->boroughVec[boroughPos].hours[hour].tolls.totalTrips == 0){
        row->tolls.hasData = FALSE;
        row->tolls.average = 0;
    } else{
        row->tolls.hasData = TRUE;
        row->tolls.average = avgTruncated(stats->q3->boroughVec[boroughPos].hours[hour].tolls.totalSum, stats->q3->boroughVec[boroughPos].hours[hour].tolls.totalTrips);
    }
    if(stats->q3->boroughVec[boroughPos].hours[hour].extra.totalTrips == 0){
        row->extra.hasData = FALSE;
        row->extra.average = 0;
    } else{
        row->extra.hasData = TRUE;
        row->extra.average = avgTruncated(stats->q3->boroughVec[boroughPos].hours[hour].extra.totalSum, stats->q3->boroughVec[boroughPos].hours[hour].extra.totalTrips);
    }
    return OK;
}

