#ifndef __query2_h__
#define __query2_h__  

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

//crea la estructura del query 2
TQuery2 initQuery2(void);

//registra un elemento a la estructura del query 2
void doQuery2(TQuery2 q2, char * name, struct tripInfo* data, float miles);  

//guarda las estructura .csv con un nombre pasado por el argumento 
int writeQuery2(TQuery2 q2, char * fileName); 

//libera la estructura y la memoria asociada
void freeQuery2(TQuery2 q2);

#endif