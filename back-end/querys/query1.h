#ifndef QUERY1
#define QUERY1  

typedef struct vec_strings
{
    char* nombre;   //nombre de cada celda
    size_t contador;  //cantida de viajes para determinada salida y llegada
}vec_strings;

typedef struct nodo_vec_strings
{
    char* nombre;  //nombre de cada elemento
    vec_strings* sub_estructura;  //el vector que guarda a vec_strings
    size_t cant_elem_secundaria;
    size_t dim_secundaria;

}nodo_vec_strings;  //esta es una sola celda

typedef struct super_vec_strings
{
    nodo_vec_strings* vec_principal;
    size_t cant_elem_principal;
    size_t dim_elem_principal;

}super_vec_strings;

//crea la estructura en la cual se guardara la estructura generada por el query1
super_vec_strings* crear_super_vec_strings(void);

//agreaga los elementos a la estructura
void añadir_par(super_vec_strings* super, char* salida,char* llegada);  


//Almacena los datos en una archivo cuyo nombre se pasa por argumento
void guardar_datos(super_vec_strings* super,char* nom_archivo);

//libera la memoria ocupada por la estructura
void liberar_super(super_vec_strings* super);

#endif 