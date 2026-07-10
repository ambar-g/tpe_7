#ifndef __query3_h__
#define __query3_h__  

typedef struct query3 * TQuery3;

//crea la estructura del query 3
TQuery3 initQuery3(void);

//Guarda un viaje en las estructura
void doQuery3(TQuery3 q3, char * borough, int hour, int tips, int tolls, int extra,double total);

//guarda en un archivo de nombre por argumento y formato .csv
int writeQuery3(TQuery3 q3, char * fileName);


//libera la estructura del query 3
void freeQuery3(TQuery3 q3);

size_t getBoroughCount(TQuery3 q3);

typedef struct{
    char * pickUpBorough;
    int hour;
    double avgWithTips;
    double avgWithTolls;
    double avgWithExtra;

} Query3Row;

Query3Row getQuery3Row(TQuery3 q3, int boroughPos);

#endif
