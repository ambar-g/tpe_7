#ifndef __query1_h__
#define __query1_h__  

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

//crea la estructura en la cual se guardara la estructura generada por el query1
TQuery1 initQuery1(void);

//agreaga los elementos a la estructura
void doQuery1(TQuery1 q1, char * pickUpZone, char * dropOffZone);

//Almacena los datos en una archivo cuyo nombre se pasa por argumento
int writeQuery1(TQuery1 q1, char * fileName);

//libera la memoria ocupada por la estructura
void freeQuery1(TQuery1 q1);

#endif