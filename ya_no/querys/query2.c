#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>  //solo para el truncamiento

#include "query2.h"
#include "common.h"
#include "queryCommon.h"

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

TQuery2 initQuery2(void)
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
void doQuery2(TQuery2 q2, char * name, struct tripInfo * data, float miles)  //busca añadir o modificar un elemento
{
    int idx;
    int num = findLongTrip(q2, name, &idx);

    if (num == NOT_FOUND)  //hay que expandir
    {
        addNewTrip(q2, name, idx, data, miles);  //acá expande y lo inserta de una
    }
    else  //con comparar me fijo si hay que ponerlo
    {
        if(compareTrips(q2, idx, data, miles))
        // si me devuelve 1, reemplazo
        {
            free(q2->longTripVec[idx].data.dropOffZone); 
            q2->longTripVec[idx].data = *data;  //la copio directamente, hago dos pasadas por llegada pero con tal de hacerlo legible la dejo pasar
            q2->longTripVec[idx].data.dropOffZone = strdup(data->dropOffZone);
            q2->longTripVec[idx].maxMiles = miles;
        } 
    } 
}

int writeQuery2(TQuery2 q2, char * fileName)  //de vuelta, es casi un calco de la de la de visualiza
{
    FILE* file = fopen(fileName,"w");
    if (file == NULL)
    {
        return ERROR;
    }
    fputs("pickUpZone;dropOffZone;longestTripDate;longestTripMiles\n",file);  //los encabezados
    for (int i = 0; i < q2->longTripDim; i++)
    {
        longTrip* temp = &(q2->longTripVec[i]);
        fprintf(file, "%s;%s;%02d/%02d/%04d %02d:%02d:%02d;%.2f\n", temp->pickUpZone, temp->data.dropOffZone, temp->data.day, temp->data.month, temp->data.year, temp->data.hour, temp->data.minute, temp->data.second, floor(temp->maxMiles * 100) / 100);
    }

    fclose(file);

    return OK;
}

void freeQuery2(TQuery2 q2)
{
    if (q2 == NULL) return;

    for (int i = 0; i < q2->longTripDim; i++)
    {
        longTrip* temp = &q2->longTripVec[i];
        free(temp->pickUpZone);
        free(temp->data.dropOffZone);
        
    }
    free(q2->longTripVec);
    free(q2);
}

//unicas 4 funciones de acceso por fuera:  Inicializar, añadir, guardar en csv y liberar