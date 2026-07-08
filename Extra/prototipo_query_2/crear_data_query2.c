#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>


int main(void)
{
    //debe producir
    //PARTIDA;LLEGADA;DIA;MES;AÑO;HORA;MINUTO;SEGUNDO;DISTANCIA_RECORRIDA
    srand(time(NULL));
    FILE* archivo=fopen("data.csv","w");
    if (archivo==NULL)
    {
        puts("ERROR AL ABRIR EL ARCHIVO");
        exit(1);
    }

    fputs("PARTIDA;LLEGADA;DIA;MES;AÑO;HORA;MINUTO;SEGUNDO;DISTANCIA_RECORRIDA\n",archivo);
    const char lugares[][100] = {
        "Buenos Aires", "Mendoza", "Bariloche", "Cordoba", "Salta",
        "Rosario", "Ushuaia", "Mar del Plata", "San Juan", "Neuquen",
        "Tucuman", "Jujuy", "Puerto Madryn", "El Calafate", "Posadas"
    };  //son 15 lugares
    //ya ahora hay que poner la info
    int cant_filas=1000;
    //PARTIDA;LLEGADA;DIA;MES;AÑO;HORA;MINUTO;SEGUNDO;DISTANCIA_RECORRIDA

    for (int i=0;i<cant_filas;i++)
    {
        int num1=rand()%(15);
        int num2=rand()%(15);
        int dia=1+rand()%(30);
        int mes=1+rand()%(12);
        int año=2020+rand()%(7);  //entre 2020 y 2026 inclusive
        int hora=rand()%(24);  //entre 0 y 23 inclusive
        int minuto=rand()%(60);  //entre 0 y 59 inclusive
        int segundo=rand()%(60);  //entre 0 y 59 inclusive
        float distancia=rand()%26;  //entre 0 y 25 millas aunque en el real sean float no debería haber problema
        //PARTIDA;LLEGADA;DIA;MES;AÑO;HORA;MINUTO;SEGUNDO;DISTANCIA_RECORRIDA
        fprintf(archivo,"%s;%s;%2d;%2d;%2d;%2d;%2d;%2d;%.2f\n",lugares[num1],lugares[num2],dia,mes,año,hora,minuto,segundo,distancia);
    }

    fclose(archivo);




    return 1;
}