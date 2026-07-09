#ifndef QUERY2
#define QUERY2  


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

//crea la estructura del query 3
vec_barrios* crear_vec_barrios(void);

//Guarda un viaje en las estructura
void registrar_viaje(vec_barrios* barrios, char* elem, int hora,int propina,int aduana,int extra,double monto);

//guarda en un archivo de nombre por argumento y formato .csv
void guardar_csv(vec_barrios* barrios, char* nom_guardado);


//libera la estructura del query 3
void liberar_vec_barrios(vec_barrios* barrios);

#endif
