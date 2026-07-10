#ifndef __query2_h__
#define __query2_h__  

typedef struct query2 * TQuery2;

//crea la estructura del query 2
TQuery2 initQuery2(void);

//registra un elemento a la estructura del query 2
void doQuery2(TQuery2 q2, char * name, struct tripInfo* data, float miles);  

//guarda las estructura .csv con un nombre pasado por el argumento 
int writeQuery2(TQuery2 q2, char * fileName); 

//libera la estructura y la memoria asociada
void freeQuery2(TQuery2 q2);

size_t getLongestTripsCount(TQuery2 q2);

typedef struct{
    char * pickUpZone;
    char * dropOffZone;
    char * date;
    double miles;
} Query2Row;

Query2Row getQuery2Row(TQuery2 q2, int longestTripPos);

#endif