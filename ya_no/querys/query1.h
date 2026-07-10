#ifndef __query1_h__
#define __query1_h__  

typedef struct query1 * TQuery1;

//crea la estructura en la cual se guardara la estructura generada por el query1
TQuery1 initQuery1(void);

//agrega los elementos a la estructura
void doQuery1(TQuery1 q1, char * pickUpZone, char * dropOffZone);

//Almacena los datos en una archivo cuyo nombre se pasa por argumento
int writeQuery1(TQuery1 q1, char * fileName);

//libera la memoria ocupada por la estructura
void freeQuery1(TQuery1 q1);

size_t getPickUpCount(TQuery1 q1);

size_t getDropOffCount(TQuery1 q1, char * pickUp);

typedef struct {
    char * pickUpZone;
    char * dropOffZone;
    size_t totalTrips
} Query1Row;

Query1Row getQuery1Row(TQuery1 q1, int pickUpPos, int dropOffPos);

#endif