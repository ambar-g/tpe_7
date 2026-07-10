#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "query1.h"
#include "common.h"
#include "queryCommon.h"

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

//se va a hacer la expansión multiplicando por 2

TQuery1 initQuery1(void)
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
    int left = 0, right=puVec->doDim - 1;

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
    return -1;
} 

static int addDropOff(puZone * puVec,char * name, int idx)
{   //funcionalmente indéntica al de la inserción principal

    if (puVec->doDim == puVec->doCap)
    {
        if (puVec->doCap == 0)  //hay que inicializarlo
        {
            puVec->doCap = 1; 
        }
        else
        {
            puVec->doCap *= 2;  //la multiplico por dos
        }
        doZone * aux = realloc(puVec->doVec,puVec->doCap*sizeof(doZone));  //recién ahora caigo en lo tonto que es el nombre vec_strings, sorry, lo corrijo después
        if (aux == NULL){
            return ERROR; // error por falta de memoria
        }
        puVec->doVec = aux;
    }  //ya ahora si puedo insertar tranquilo

    
    for (size_t i = puVec->doDim; i > idx; i--)
    {
        puVec->doVec[i] = puVec->doVec[i - 1];
    }  //ya ahora se copio la información, falta insertar al nuevo elemento

    //falta copiar la info nomás
    puVec->doVec[idx].doName = strdup(name);
    puVec->doVec[idx].trips = 1;  //es el primer viaje
    puVec->doDim++;

    return OK;  //copiado hecho
}

void doQuery1(TQuery1 q1, char * pickUpZone, char * dropOffZone)  //le llegan el lugar de salida y de llegada y lo guarda en un super_vec_string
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


void freeQuery1(TQuery1 q1)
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

//ahora solo falta nomas una función que gaurde en el almacenamiento todos los datos,  es practicente identica a la de visualización
int writeQuery1(TQuery1 q1, char * fileName)
{
    FILE* file=fopen(fileName,"w");
    if (file == NULL)
    {
        return ERROR; // error al escribir el file
    }

    fputs("pickUpZone;dropOffZone;totalTrips\n",file); //el nombre de las columnas

    for (size_t i = 0; i < q1->puDim; i++)
    {
        for (size_t j = 0; j < q1->puVec[i].doDim; j++)
        {
            fprintf(file, "%s;%s;%zu\n", q1->puVec[i].puName, q1->puVec[i].doVec[j].doName, q1->puVec[i].doVec[j].trips);
        }
    }
    fclose(file);
    return OK;
}

//unicas 4 funciones de acceso por fuera:  Inicializar, añadir, guardar en csv y liberar

