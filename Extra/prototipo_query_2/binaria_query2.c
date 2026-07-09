#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>  //solo para el truncamiento


typedef struct info
{
    char* llegada;
    int dia;
    int mes;
    int año;
    int hora;
    int minuto;
    int segundo;  // DD/MM/YYYY HH:MM:SS)
}info;

typedef struct viaje_largo
{
    char* salida;  //por donde se ordena
    info  data;  //todo lo que no se va a comparar
    float dist_max;
} viaje_largo;//se tiene que buscar por "salida"


typedef struct vec_max_dist
{
    viaje_largo* vec_principal;   //vector dinámico de los struct viaje_largo
    int dim_vec_principal;
    int cant_vec_principal;

}vec_max_dist;

vec_max_dist* crear_vec_max_dist(void)
{   
    vec_max_dist* temp=calloc(1,sizeof(vec_max_dist));
    if (temp==NULL)
    {
        puts("ERROR AL ALOCAR MEMORIA PARA EL VEC_MAX_DIST");
        exit(1);
    }
    return temp;  //todo en 0/NULL
}

int busqueda_bin_vec_max_dist(vec_max_dist* max_dist, char* elem,int* indice)  //la misma función, devuelve el indice o -1 (y el real por argumento)
{
    int izq=0, der=max_dist->cant_vec_principal-1;
    while(izq <= der)
    {
        int medio=(izq+der)/2;
        int comp=strcmp(elem,max_dist->vec_principal[medio].salida);

        if (comp==0)
        {
            return medio;  //se encontró
        }

        if (comp<0)  //está en la mitad inferior
        {
            der=medio-1;
        }

        else  //comp > 0 , está en la mitad derecha
        {
            izq=medio+1;
        }

    }
    *indice=izq;  //es acá donde hay que expandir,  igual la funcion de añadir va a ser un poco distinta
    return -1;
}

void expandir_vec_max_dist(vec_max_dist* max_dist, char* elem, int indice, info* data, float dist_max)
{   //crea el nodo, y le copia toda la data.
    if (max_dist->cant_vec_principal==max_dist->dim_vec_principal)
    {
        if (max_dist->dim_vec_principal==0)
        {
            max_dist->dim_vec_principal=1;  //lo empieza
        }
        else
        {
            max_dist->dim_vec_principal*=2;  // lo duplica para hacerlo rápido
        }
        max_dist->vec_principal=realloc(max_dist->vec_principal, max_dist->dim_vec_principal * sizeof(viaje_largo));
        if (max_dist->vec_principal==NULL)
        {
            puts("ERROR AL EXPANDIR EL VECTOR PRINCIPAL");
            exit(1);
        }
        //ya ahora puedo acceder tranquilo
    }

    for (int i=max_dist->cant_vec_principal; i > indice; i--)
    {
        max_dist->vec_principal[i]=max_dist->vec_principal[i-1];  //los muevo todos para dejar indice libre
    }
    max_dist->vec_principal[indice].data=*data;  //para hacerlo de facil lectura
    max_dist->vec_principal[indice].data.llegada = strdup(data->llegada);  //para que tenga su propio espacio de memoria
    max_dist->vec_principal[indice].salida=strdup(elem);
    max_dist->vec_principal[indice].dist_max=dist_max;  //le metí toda la info
    max_dist->cant_vec_principal++;

    return;
}

static int comparar_horarios(info* data1, info* data2)  //devuelve 0 si el horario data 1 es menor o igual que el de data 2, 1 en caso contrario
{
    if (data1->hora < data2->hora)  
    {
        return 0;
    }

    if (data1->hora > data2->hora)  //data 2 es mas reciente
    {
        return 1;
    }

    else  //misma hora, hay que ver por minutos
    {
        if (data1->minuto < data2->minuto)
        {
            return 0;
        }
        if (data1->minuto > data2->minuto)
        {
            return 1;
        }
        else    //desempate final por segundos
        {
            if (data1->segundo <= data2->segundo)  //ya acá hago el igual para en todo caso evitar tener que hacer el copiado
            {
                return 0;
            }
            else 
            {
                return 1;  
            }
        }

    }

}

static int comparar_fechas(info* data1, info* data2) //devuelve 0 si la decha de data1 es menor o igual que el de data2, 1 en caso contrario.  En caso de empate llama a comparar_horarios
{
    if (data1->año < data2->año)
    {
        return 0;
    }
    if (data1->año > data2->año)
    {
        return 1;
    }
    else //desempate por mes
    {
        if (data1->mes < data2->mes)
        {
            return 0;
        }
        if (data1->mes > data2->mes)
        {
            return 1;
        }
        else  //desempate por dia
        {
            if (data1->dia < data2->dia)
            {
                return 0;
            }
            if (data1->dia > data2->dia)
            {
                return 1;
            }

            else  //desempate por horario, llamo a la función auxiliar
            {
                return comparar_horarios(data1,data2);
            }
        }
    }
}

void comparar_vec_max_dist(vec_max_dist* max_dist, int indice, info* data, float dist)
{   //se llama a expandir o comparar, acá se actualiza (o no) la dist_maxima y la info

    if (max_dist->vec_principal[indice].dist_max > dist)  //no hay que cambiar nada
    {
        return;
    }
    if (max_dist->vec_principal[indice].dist_max == dist)  //hay que comparar por fecha y agarrar al mas reciente
    {
        int bandera=comparar_fechas(& (max_dist->vec_principal[indice].data),data );

        if (bandera==0)  //hay que reemplazar la data,  recién me doy cuenta tarde de que debería ser al revez, lo cambio mas tarde
        {
            free(max_dist->vec_principal[indice].data.llegada);
            max_dist->vec_principal[indice].data=*data;  //la copio directamente,  hago dos pasadas por llegada pero con tal de hacerlo legible la dejo pasar
            max_dist->vec_principal[indice].data.llegada=strdup(data->llegada);
        }
        //si no se dispara bandera la actual es mas reciente y por ende no cambia
        return;
    }
    //en el else dist es mayor, ya se que hay que copiarlo.  copio el codigo de arriba
    free(max_dist->vec_principal[indice].data.llegada); 
    max_dist->vec_principal[indice].data=*data;  //la copio directamente,  hago dos pasadas por llegada pero con tal de hacerlo legible la dejo pasar
    max_dist->vec_principal[indice].data.llegada=strdup(data->llegada);
    max_dist->vec_principal[indice].dist_max=dist;
   

    return;

}

void registrar_dist(vec_max_dist* max_dist,char* elem, info* data,float dist)  //busca añadir o modificar un elemento
{
    int indice;
    int num=busqueda_bin_vec_max_dist(max_dist,elem,&indice);

    if (num==-1)  //hay que expandir
    {
        expandir_vec_max_dist(max_dist,elem,indice,data,dist);  //acá expande y lo inserta de una
    }
    else  //con comparar me fijo si hay que ponerlo
    {
        comparar_vec_max_dist(max_dist, indice,data,dist);
    }
    return; 


}

void visualizar(vec_max_dist* max_dist)
{
    for (int i=0; i < max_dist->cant_vec_principal;i++)
    {
        viaje_largo* temp=&(max_dist->vec_principal[i]);
        printf("%s;%s;%02d/%02d/%04d %02d:%02d:%02d;%.2f\n",temp->salida,temp->data.llegada,temp->data.dia,temp->data.mes,temp->data.año,temp->data.hora,temp->data.minuto,temp->data.segundo,floor(temp->dist_max*100)/100);

    // char* llegada;
    // int dia;
    // int mes;
    // int año;
    // int hora;
    // int minuto;
    // int segundo;  // DD/MM/YYYY HH:MM:SS)
    }


}

void leer_archivo(vec_max_dist* max_dist,char* nom_archivo)
{
    FILE* archivo=fopen(nom_archivo,"r");
    if (archivo==NULL)
    {
        puts("ERROR AL ABRIR EL ARCHIVO");
        exit(1);
    }
    char buffer[1024];
    fgets(buffer,sizeof(buffer),archivo);  //se come la primera linea



    //PARTIDA;LLEGADA;DIA;MES;AÑO;HORA;MINUTO;SEGUNDO;DISTANCIA_RECORRIDA
    //fprintf(archivo,"%s;%s;%2d;%2d;%2d;%2d;%2d;%2d;%.2f\n",lugares[num1],lugares[num2],dia,mes,año,hora,minuto,segundo,distancia);
    info data;  //donde se va a guardar todo
    char partida[1024];
    char llegada[1024];
    float distancia;
    while( fscanf(archivo," %1000[^;];%1000[^;];%2d;%2d;%4d;%2d;%2d;%2d;%f\n",
        partida,llegada,&data.dia,&data.mes,&data.año,&data.hora,&data.minuto,&data.segundo,&distancia) == 9 )   //que quilombo que es esto
    {
        data.llegada = llegada;  //lo paso así porque total las funciones de adentro hacen strdup
        registrar_dist(max_dist,partida,&data,distancia);
    }


    fclose(archivo);
    return;
}

void guardar_archivo(vec_max_dist* max_dist,char* nom_guardado)  //de vuelta, es casi un calco de la de la de visualiza
{
    FILE* archivo=fopen(nom_guardado,"w");
    if (archivo==NULL)
    {
        puts("ERROR AL ABRIR EL ARCHIVO DE GUARDADO");
        exit(1);
    }
    fputs("PARTIDA;LLEGADA;DIA;MES;AÑO;HORA;MINUTO;SEGUNDO;DISTANCIA_RECORRIDA\n",archivo);  //los encabezados
    for (int i=0; i < max_dist->cant_vec_principal;i++)
    {
        viaje_largo* temp=&(max_dist->vec_principal[i]);
        fprintf(archivo,"%s;%s;%02d/%02d/%04d %02d:%02d:%02d;%.2f\n",temp->salida,temp->data.llegada,temp->data.dia,temp->data.mes,temp->data.año,temp->data.hora,temp->data.minuto,temp->data.segundo,floor(temp->dist_max*100)/100);

    // char* llegada;
    // int dia;
    // int mes;
    // int año;
    // int hora;
    // int minuto;
    // int segundo;  // DD/MM/YYYY HH:MM:SS)
    }
    fclose(archivo);

}

void liberar_vec_max_dist (vec_max_dist* max_dist)
{
    if (max_dist==NULL)
    {
        return;
    }

    for (int i=0; i < max_dist->cant_vec_principal;i++)
    {
        viaje_largo* temp= &max_dist->vec_principal[i];
        free(temp->salida);
        free(temp->data.llegada);
        
    }
    free(max_dist->vec_principal);
    free(max_dist);

}


int main(void)
{
    vec_max_dist* max_dist=crear_vec_max_dist();
    leer_archivo( max_dist,"data.csv");

    visualizar(max_dist);
    guardar_archivo(max_dist,"organizado.csv");
    liberar_vec_max_dist(max_dist);




    return 0;
}