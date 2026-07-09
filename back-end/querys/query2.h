#ifndef QUERY2
#define QUERY2  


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



//crea la estructura del query 2
vec_max_dist* crear_vec_max_dist(void);

//registra un elemento a la estructura del query 2
void registrar_dist(vec_max_dist* max_dist,char* elem, info* data,float dist);  

//guarda las estructura .csv con un nombre pasado por el argumento 
void guardar_archivo(vec_max_dist* max_dist,char* nom_guardado); 

//libera la estructura y la memoria asociada
void liberar_vec_max_dist (vec_max_dist* max_dist);

#endif