#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

typedef struct par_viajes_monto
{
    double monto_total;
    size_t viajes_total;

}par_viajes_monto;

typedef struct par_horario_barrio
{
    par_viajes_monto propina;
    par_viajes_monto aduana;
    par_viajes_monto extra;
} par_horario_barrio;

typedef struct vec_horarios
{
   par_horario_barrio franjas_horarias[24];  //la poscicion ya te dice la hora
   char* nombre;  //el nombre del barrio 
}vec_horarios;

typedef struct vec_barrios
{
    vec_horarios* vec_principal;  //vector de pares barrio / vec_horarios
    int cant_elem_principal;  //me havía un underflow cuando usaba size_t
    size_t dim_elem_principal;
}vec_barrios;

vec_barrios* crear_vec_barrios(void)
{   //iniciliza la estructura
    vec_barrios* temp=calloc(1,sizeof(vec_barrios));
    if (temp==NULL)
    {
        puts("ERROR EN LA CREACION DE VEC_BARRIOS");
        exit(1);
    }
    return temp;
}

static int busqueda_bin_vec_barrios(vec_barrios* barrios,char* elem,int* indice)  //devuelve el índice o sino -1 si es que hay que ampliar
{
    int izq=0, der=barrios->cant_elem_principal-1;

    while (izq<=der)
    {   
        int medio=(izq+der)/2;
        int comp=strcmp(elem,barrios->vec_principal[medio].nombre);
        if (comp==0)
        {
            //se encontró
            return medio;
        }
        if (comp < 0)  //hay que pasar la mitad inferior
        {
            der=medio-1;
        }
        else  //hay que pasar la derecha superior
        {
            izq=medio+1;
        }

    }//no está dentro, paso su ubicación por indice
    *indice=izq;  //este es el índice al cual hay que añadirle y desplazar todo el resto a la derecha
    return -1;
}

static void expandir_vec_barrios(vec_barrios* barrios,char* elem,int indice)
{
    if (barrios->cant_elem_principal==barrios->dim_elem_principal)
    {
        if (barrios->dim_elem_principal==0)
        {
            barrios->dim_elem_principal=1;
        }
        else
        {
            barrios->dim_elem_principal*=2;  //duplica la memoria alocada
        }
        barrios->vec_principal=realloc(barrios->vec_principal,barrios->dim_elem_principal * sizeof(vec_horarios));
        if (barrios->vec_principal==NULL)
        {
            puts("ERROR AL AMPLIAR EL VECTOR");
            exit(1);
        }
    }  //ya hay memoria, ahora hay que deplazar todo uno a la derecha
    for (size_t i=barrios->cant_elem_principal; i>indice;i--)
    {
        barrios->vec_principal[i]=barrios->vec_principal[i-1];  //deplazo todo uno a la derecha abriendo el espacio "indice"
    }
    barrios->vec_principal[indice].nombre=strdup(elem);   
    par_horario_barrio vacio={0};  //trucaso que encontré para evitar hacer todo manualmente y hacer un quilombo de código,  setea todo en cero
    for (int j=0; j < 24 ;j++)  // 24 celdas horarias con todo inicializado en 0
    {
        barrios->vec_principal[indice].franjas_horarias[j]=vacio;
    }
    barrios->cant_elem_principal++;
    return;
}

void registrar_viaje(vec_barrios* barrios, char* elem, int hora,int propina,int aduana,int extra,double monto)  //el contenido a buscar/añadir y las tres banderas
{
    //viaje ya está registrado,  hay que sumarle nomas ahora
    int indice, num;  
    num=busqueda_bin_vec_barrios(barrios,elem,&indice);
    if (num==-1)
    {   //hay que ampliar
        expandir_vec_barrios(barrios,elem,indice);
        num=indice;
    }

    //ahora vienen las sumas
    if (propina)
    {
        barrios->vec_principal[num].franjas_horarias[hora].propina.monto_total+=monto;
        barrios->vec_principal[num].franjas_horarias[hora].propina.viajes_total++;
    }
    if (aduana)
    {
        barrios->vec_principal[num].franjas_horarias[hora].aduana.monto_total+=monto;
        barrios->vec_principal[num].franjas_horarias[hora].aduana.viajes_total++;
    }
    if (extra)
    {
        barrios->vec_principal[num].franjas_horarias[hora].extra.monto_total+=monto;
        barrios->vec_principal[num].franjas_horarias[hora].extra.viajes_total++;
    }
    return;
}

void liberar_vec_barrios(vec_barrios* barrios)
{
    if (barrios==NULL)
    {
        return;
    }
    for (size_t i=0; i < barrios->cant_elem_principal;i++)
    {
        free(barrios->vec_principal[i].nombre);
    }
    free(barrios->vec_principal);
    free(barrios);
    return;
}

void guardar_query3(vec_barrios* barrios, char* nom_guardado)
{
    FILE* archivo=fopen(nom_guardado,"w");
    if (archivo==NULL)
    {
        puts("ERROR AL ABRIR ARCHIVO DE GUARDADO");
        exit(1);
    }
    fputs("SALIDA;HORA_SALIDA;PROM_TIPS;PROM_TOLLS;PROM_EXTRA_CHARGES\n",archivo);  //el encabezado

    for (size_t i=0; i<barrios->cant_elem_principal;i++)  //copiado del visualizador
    {   //para iterar por la principal,  

        for (int j=0; j < 24; j++)  //una por cada hora
        {
            par_horario_barrio* temp=&( barrios->vec_principal[i].franjas_horarias[j]);  //la dirección de memoria de la celda actual a inspeccionar
            if (temp->propina.viajes_total!=0  || temp->aduana.viajes_total!=0 || temp->extra.viajes_total!=0)   //no está vacío así que hay que escribir aunque sea un campo
            {  //me rompia la cabeza con como hacerlo limpio (dado que uno es %d y el otro %s) pero me acordé que printf (y fprintf) solo graban 
               //el final de linea cuando yo lo digo asó que puedo correr tres condicionales y recién al final poner el salto de linea
               fprintf(archivo,"%s;%d;",barrios->vec_principal[i].nombre,j);
               (temp->propina.viajes_total) ?  (fprintf(archivo,"%.2f;",floor(100*temp->propina.monto_total/temp->propina.viajes_total)/100)) : (fprintf(archivo,"N/A;"));  //hay propina
               (temp->aduana.viajes_total) ?  (fprintf(archivo,"%.2f;",floor(100*temp->aduana.monto_total/temp->aduana.viajes_total)/100)) : (fprintf(archivo,"N/A;"));  //hay aduana 
               (temp->extra.viajes_total) ?  (fprintf(archivo,"%.2f\n",floor(100*temp->extra.monto_total/temp->extra.viajes_total)/100)) : (fprintf(archivo,"N/A\n"));  //hay extra y el espacio final
            }
            //else, hay que saltear la linea
        }
    }
    fclose(archivo);
}


//unicas 4 funciones de acceso por fuera:  Inicializar, añadir, guardar en csv y liberar