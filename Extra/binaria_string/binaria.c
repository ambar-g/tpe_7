#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>



//se va a hacer la expansión multiplicando por 2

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

super_vec_strings* crear_super_vec_strings(void)
{
    super_vec_strings* temp=malloc(sizeof(super_vec_strings));
    temp->vec_principal=NULL;
    temp->cant_elem_principal=0;
    temp->dim_elem_principal=0;
    return temp;
}  //todo en 0 y NULL


nodo_vec_string* crear_super_vec_strings(super_vec_string* super,char* elem,int* indice)  //devuelve el indice donde se encontró o si no lo hizo devuelve -1 y por indice donde debería estar 
{   //de forma binaria busca a elem en el string
    int izq=0, der=super->cant_elem_principal -1;
    while (izq <= der)
    {
        int medio= (izq+der)/2;
        int comp=strcmp(elem,super->vec_principal[medio].nombre);
        if (comp==0)
        {
            return medio;  //se encontró
        }
        if (comp < 0)
        {
            der=medio-1;  //reajusto los límites
        }
        else //comp > 0
        {
            izq=medio;
        }
    }
    //esto es que ffaló y dbería ir en una posición "intermedia",  indice devuelve donde debería estar
    //  y por extensión determina que los indices que siguen deben desplazarse uno a la deracha
    *indice=izq;
    return -1;  //hay que che
} 