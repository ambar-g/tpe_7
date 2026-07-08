typedef struct par_viajes_monto
{
    double monto_total;
    size_t viajes_total;

}par_viajes_monto;

typedef struct horario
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
    size_t cant_elem_principal;
    size_t dim_elem_principal;
}vec_barrios;