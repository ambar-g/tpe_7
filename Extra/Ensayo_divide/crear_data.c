#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int main(void)
{
    srand(time(NULL)); 
    size_t cant_filas=10000;  //arbitrario

   

    //Esta función es para crear la base de datos
    int num_min='A';
    int num_max='Z';

    int num1, num2;
    FILE* archivo=fopen("data.csv","w");
    if (archivo==NULL)
    {
        return 0;
    }


    fputs("Salida;Entrada\n",archivo);
    for (size_t i=0;i<cant_filas;i++)
    {
        num1=num_min+rand()%(num_max-num_min+1);  //el caracter de salida
        num2=num_min+rand()%(num_max-num_min+1);  //el caracter de llegada
        fprintf(archivo,"%d;%d\n",num1,num2);  //exribe ambos en el formtado deseado
    }
    fclose(archivo);
    return 0;

}