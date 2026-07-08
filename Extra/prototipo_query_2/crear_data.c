#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

int main(void)
{
    srand(time(NULL));
    FILE* archivo=fopen("data.csv","w");
    //SALIDA;HORA_SALIDA;MINUTOS_SALIDA;SEGUNDOS_SALIDA;HAS_TIPS;HAS_TOLLS;HAS_EXTRA_CHARGES;TOTAL_AMOUNT
    fputs("SALIDA;HORA_SALIDA;MINUTOS_SALIDA;SEGUNDOS_SALIDA;HAS_TIPS;HAS_TOLLS;HAS_EXTRA_CHARGES;TOTAL_AMOUNT\n",archivo);  //los nombres de la columnas y el formato

    char lugares[10][40]={"Buenos aires","Ushuaia","La pampa","Ituzaingo","Ezeiza","Rosario","Tigre","Bahia blanca","Posadas","Bariloche"};
    int num_filas=100000;

    for (int i=0;i < num_filas;i++)
    {
        int num=rand()%(10);  //entre 0 y 9 inclusive
        char* lugar=strdup(lugares[num]);
        int hora=rand()%(61);
        int minutos=rand()%(61);
        int segundos=rand()%(61);
        int has_tips=rand()%2;  //1 o 0
        int has_tolls=rand()%2;
        int has_extra_charges=rand()%2;
        float total_amount=10+rand()%41;  //entre 10 y 50,  
        //toda la data a cargar
        fprintf(archivo,"%s;%d;%d;%d;%d;%d;%d;%.2f\n",lugar,hora,minutos,segundos,has_tips,has_tolls,has_extra_charges,total_amount);
        free(lugar);
    }
    fclose(archivo);
    return 1;
}