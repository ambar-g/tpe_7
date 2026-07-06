#include <stdio.h>
#include <stdlib.h>
typedef struct {

    /* fecha */

    int day;
    int month;
    int year;

    /* hora */

    int hour;
    int minute;
    int second;

    int duration;

    double miles;

    int pickup;

    int dropoff;

    char  payment[15];  //son hasta 13 caracteres y el cero

    int hasTips;

    int hasTolls;

    int hasExtra;

    double fare;

    double total;

} Trip;

//se va a extaer la información de la tabla a un struct de tipo Trip. 
//Se hace por un tad para solo cargar la información correspondiente a UN solo renglón,  se opera sobre el struct 
// y se reutiliza la memoria (se pisa el struct) para operar sobre la próxima linea
//así tenemos un uso de memoria constante


int get_line_NYC(Trip* info,FILE* archivo)  //devuelve 1 si pudo leer el contenido, 0 si no
{
    
    //para leer la data del archivo con scanf, acordarse de quitale las palabras descriptivas y los espacios entre las variables.
    // fscanf(archivo,"
    //     %d; day 
    //     %d; month
    //     %d; year
    //     %d; hour
    //     %d; minute
    //     %d; second
    //     %d; duration
    //     %f; miles
    //     %d; pickup
    //     %d; dropoff
    //     %s; payment
    //     %d; tips
    //     %d; tolls
    //     %d; extra charges
    //     %f; fare
    //     %f;total
    //     "
    //     ,info->day,info->month,info->year,info->hour,info->minute,info->second,info->duration,info->miles,info->pickup,info->dropoff,info->payment,info->hasTips,info->hasTolls,info->hasExtra,info->fare,info->total);
    return fscanf(archivo,"%d;%d;%d;%d;%d;%d;%d; %lf; %d; %d; %14s; %d; %d; %d;  %lf; %lf;"
        ,&info->day,&info->month,&info->year,&info->hour,&info->minute,&info->second,&info->duration,&info->miles,&info->pickup,&info->dropoff,info->payment,&info->hasTips,&info->hasTolls,&info->hasExtra,&info->fare,&info->total);
}

int main(void)
{
    Trip* info=malloc(sizeof(Trip));  
    if (info==NULL)
    {
        puts("ERROR");
        return 0;
    }
    FILE* archivo=fopen("data.csv","r");
    if (archivo==NULL)
    {
        puts("ERROR");
        return 0;
    }



    //serían tres acciones:


    //acá al inicio se harían las inicializaciones de los TADS para guardas cada una el tipo de dato que requise


    while(get_line_NYC(info,archivo)==16)  //extrae toda la info.  Para cuando encuentra el OEF o si hay alguna lectura erroneas
    {
        //por aquí info posee toda la información de la linea.  Se llaman tres funciones para que almacenen lo que nescesitan 

        //ahora está el quilombo.  ¿Como pomos se ordenan?
        //porque se puede guardar todo en una lista (supongamos) pero no se puede simplemente esperar que en la memoria entren tres cadenas distintas
        // (acordarse que se presume que NO ENTRA TODO EL CSV EN MEMORIA, mucho menos tres aunque sean mas flacos)
        //también una vez están subidos 

    }

    //ya por fuera no queda nada para leer.  Se termina el ciclo
    //también es cuando las funciones princiáles deberían cerrar sus archivos correspondientes
    
    fclose(archivo);
    free(info);

    return 0;
}