#include <stdio.h>
#include <stdlib.h>


typedef struct información_normalizada
{
    char* zona_salida;  //zone query 1 y 2
    char* zona_llegada;  //zone query 1 y 2 
    char* barrio_salida;  //borough del query 3


    int dia,mes,año,hora,minuto,segundo;  //para el querie 2 y 3

    float distancia;  //para el query 2

    int bandera_tips,bandera_tolls,bandera_extra;  //para el query 3

    double monto_total;  //para el query 3

}información_normalizada;

typedef struct zona
{
    int id;
    char* borough;   //para el query 1 y 2
    char* zone;    //para el query 3

}zona;

typedef struct vec_zonas
{
    zona* vec_principal;  //organizada de forma ascendente por ID
    int dim_vec_principal;
    int cant_vec_principal;
}vec_zonas;

//primero y antes que nada va a abrir el zones.csv y extraerle toda la info.  Después cuando vaya linea por linea 
//va a ir traduciendo los ID a los chars de zonas.  De importancia es que puede pasar char* así nomás porque las funciones
//leen el char* pero siempre lo copian con strdup así que no hay problemas con pisarlo después

//de vuelta, a usar la muy util busqueda binaria para armar el vector (aunque ahora sea por int) ordenado en forma ascendente 

// ¿Por que no hacerlo con idexión directa? principalmente porque hay dos formatos de ID,  el de chicago son números gigantes con
//grandes espacios entre sí y no hay una función elemental para mapear esos numeros grandes a algunos mas chicos
//y mas continuos como los de NYC.  así que se usa binario que ordena limpio sin importar si los ID 
//son 1 2 3 o 99832 100543 102432 

vec_zonas* crear_vec_zonas()
{
    vec_zonas* temp=calloc(1,sizeof(vec_zonas));
    if (temp==NULL)
    {
        puts("ERROR AL ALOCAR MEMORIA PARA EL TRADUCTOR");
        exit(1);  //el programa sin esto falla
    }
    return temp;
}

//la misma de siempre
int busqueda_binaria_traductor(vec_zonas* vec,int ID,int* indice)  //dado un ID te dice donde debería guardarse en el traductor.
{
    int izq=0, der=vec->cant_vec_principal-1;

    while (izq<=der)
    {
        int medio=(izq+der)/2;
        if (vec->vec_principal[medio].id==ID)
        {
            return medio;  //se encontró
        }
        if (vec->vec_principal[medio].id > ID)  //paso la mitad inferior
        {
            der=medio-1;
        }
        else  //paso la mitad superior
        {
            izq=medio+1;
        }
    }
    //está por fuera, devuevle -1 y por indice te dice donde debería estar,  
    *indice=izq;  //paso donde debería estar
    return -1;
}


void expandir_traductor(vec_zonas* vec,int ID, int indice,char* borough,char* zone)  //se llama si antes dio -1
{
    //primero me fijo si hay memoria y amplio (siempre mas de lo mismo que en las querys)
    if (vec->dim_vec_principal==vec->cant_vec_principal)
    {   
        if (vec->dim_vec_principal==0)
        {
            vec->dim_vec_principal=1;
        }
        else
        {
            vec->dim_vec_principal*=2;  //lo duplica
        }
        vec->vec_principal=realloc(vec->vec_principal,vec->dim_vec_principal * sizeof(zona));  //nuevo tamaño * tamaño celda
        if (vec->vec_principal==NULL)
        {
            puts("ERROR AL AMPLIAR EL VECTOR TRADUCTOR");
            exit(1);
        }
    }
    //ahora hay que deplazar a la izquierda
    for (int i=vec->cant_vec_principal; i > indice;i--)
    {
        vec->vec_principal[i]=vec->vec_principal[i-1];  //
    }
    //ahora ya hay espacio para copiar la info
    vec->vec_principal[indice].id=ID;
    free(vec->vec_principal[indice].zone);
    free(vec->vec_principal[indce].borough);  //para que no se me escapen
    vec->vec_principal[indice].zone=strdup(zone);
    vec->vec_principal[indice].borough=strdup(borough);
    vec->cant_vec_principal++;
    return;  //ya está todo copiado
}
