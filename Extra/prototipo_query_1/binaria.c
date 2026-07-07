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
    if (temp==NULL)
    {
        puts("NO ENCONTRÓ MEMORIA PARA CREAR EL SUPER_VEC_STRINGS");
        exit(1);
    }
    temp->vec_principal=NULL;
    temp->cant_elem_principal=0;
    temp->dim_elem_principal=0;
    return temp;
}  //todo en 0 y NULL

int busqueda_bin_principal(super_vec_strings* super,char* elem,int* indice)  //devuelve el indice donde se encontró o si no lo hizo devuelve -1 y por indice donde debería estar 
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
            izq=medio+1;
        }
    }
    //esto es que faló y dbería ir en una posición "intermedia",  indice devuelve donde debería estar
    //  y por extensión determina que los indices que siguen deben desplazarse uno a la deracha
    *indice=izq;
    return -1; 
} //fijarse si devuelve o no -1, en base a eso llamar a insertar_principal

void insertar_principal(super_vec_strings* super,char* elem,int indice)
{
    //en caso de ser nescesario amplia el vector (duplica su tamaño actual)
    // deplaza todos los elementos un nodo a la derecha y inserta al elemento
    if (super->cant_elem_principal==super->dim_elem_principal) //hay que ampliar, lo duplico
    {
        if (super->dim_elem_principal==0)
        {
            super->dim_elem_principal=1;  //le da su primer valor
        }
        else
        {
            super->dim_elem_principal*=2;
        }
        super->vec_principal=realloc(super->vec_principal,super->dim_elem_principal*sizeof(nodo_vec_strings));//ya se actualizo la dim,duplica el tamaño alocado
        if (super->vec_principal==NULL)
        {
            puts("ERROR AL AGRANDAR EL VECTOR PRINCIPAL");
            exit(1);
        }
    }

    for (int i=super->cant_elem_principal; i > indice; i--)
    {
        super->vec_principal[i]=super->vec_principal[i-1];  //mueve todo un lugar a la derecha
    }
    super->vec_principal[indice].nombre=strdup(elem);  //pone en la posición prescisa
    super->vec_principal[indice].sub_estructura=NULL;
    super->vec_principal[indice].cant_elem_secundaria=0;
    super->vec_principal[indice].dim_secundaria=0;
    
    super->cant_elem_principal++;
    return;

} 

int busqueda_bin_secundaria(nodo_vec_strings* nodo, char* elem, int* indice) //devuelve 1 si lo encontró (y suma al contador),  -1 si no y por indice donde lo debería encontrar
{
    int izq=0, der=nodo->cant_elem_secundaria-1;

    while (izq <= der)
    {
        int medio=(izq+der)/2;
        int comp=strcmp(elem,nodo->sub_estructura[medio].nombre);

        if (comp==0)  //se encontró, hay que sumarle al contador
        {
            nodo->sub_estructura[medio].contador++;
            return 1;   
        }

        if (comp < 0 )  //esta en la primera mitad 
        {
            der=medio-1;  //ajusto limite superior
        }
        else  //comp > 0
        {
            izq=medio+1;
        }
    }
    //significa que no lo encontró.  hay que pasar por argumento donde debería de estar
    *indice=izq;  //donde debería de estar
    return -1;
} 

void insertar_secundario(nodo_vec_strings* nodo,char* elem,size_t indice)
{   //funcionalmente indéntica al de la inserción principal

    if (nodo->cant_elem_secundaria==nodo->dim_secundaria)
    {
        if (nodo->dim_secundaria==0)  //hay que inicializarlo
        {
            nodo->dim_secundaria=1; 
        }
        else
        {
            nodo->dim_secundaria*=2;  //la multiplico por dos
        }
        nodo->sub_estructura=realloc(nodo->sub_estructura,nodo->dim_secundaria*sizeof(vec_strings));  //recién ahora caigo en lo tonto que es el nombre vec_strings, sorry, lo corrijo después
        if (nodo->sub_estructura==NULL)
        {
            puts("ERROR AL AMPLIAR EL VECTOR SECUNDARIO");
            exit(1);
        }
    }  //ya ahora si puedo insertar tranquilo

    
    for (size_t i=nodo->cant_elem_secundaria; i> indice;i--)
    {
        nodo->sub_estructura[i]=nodo->sub_estructura[i-1];
    }  //ya ahora se copio la información, falta insertar al nuevo elemento

    //falta copiar la info nomás
    nodo->sub_estructura[indice].nombre=strdup(elem);
    nodo->sub_estructura[indice].contador=1;  //es el primer viaje
    nodo->cant_elem_secundaria++;
    return;  //copiado hecho
}

void añadir_par(super_vec_strings* super, char* salida,char* llegada)  //le llegan el lugar de salida y de llegada y lo guarda en un super_vec_string
{
    int indice;
    int num1=busqueda_bin_principal(super,salida,&indice);
    if (num1==-1)  //hay que crear un nodo nuevo si es ==-1
    {
        insertar_principal(super,salida,indice);  //inserta al elemento
        num1=indice; 
    }
    //ya ahora num1 me dice a que celda principal pertenece

    //ahora hay que sumarlo a la estructura secundaria
    int num2=busqueda_bin_secundaria( &super->vec_principal[num1],llegada,&indice);  //ya acá o le suma o crea a la vec_string nuevo (nueva combinación)
    if (num2==-1)  //hay que ampliar la sub_:estructura
    {
        insertar_secundario(&super->vec_principal[num1],llegada,indice);
    }

    return;
}

//ya es por el "main" que se le va a pasar la información un renglon a la vez.
//hago una función para poder ver los resultados

void visualizar( super_vec_strings* super)
{
    if (super==NULL||super->vec_principal==NULL)
    {
        puts("Está vacío");
        return;
    }
    //ahora si empieza a imprimir
    puts("SALIDA;LLEGADA;CANT_VIAJES");
    for (size_t i=0;i < super->cant_elem_principal;i++)
    {
        //ahora por el bucle secundatrio

        for (size_t j=0;j < super->vec_principal[i].cant_elem_secundaria;j++)
        {
            printf("%s;%s;%zu\n",super->vec_principal[i].nombre,super->vec_principal[i].sub_estructura[j].nombre,super->vec_principal[i].sub_estructura[j].contador);  //%zu es para size_t
        }
    }

    return;
}

void liberar_super(super_vec_strings* super)
{
    if (super==NULL){
        return;
    }

    for(size_t i=0; i< super->cant_elem_principal;i++)
    {
        for (size_t j=0;j < super->vec_principal[i].cant_elem_secundaria;j++)
        {
            free(super->vec_principal[i].sub_estructura[j].nombre);  //libera todos los nombres

        }
        free(super->vec_principal[i].sub_estructura);  //libera al sub_vector
        free(super->vec_principal[i].nombre);  //Libera el espacio del nombre


    }
    free(super->vec_principal);
    free(super);
}

void leer_archivo(super_vec_strings* super,char* nom_archivo)  //función testeo integradora para actuar sobre el dataset ejemplo
{
    FILE* archivo=fopen(nom_archivo,"r");
    if (archivo==NULL)
    {
        puts("ARCHIVO NO ENCOTNRADO");
        exit(1);
    }
    char buffer1[1024];
    char buffer2[1024];
    fgets(buffer1,sizeof(buffer1),archivo);  //limpia la primera linea, ahora estamos en data pura

    while ( fscanf(archivo," %1023[^;];%1023[^\n]",buffer1,buffer2)==2)
    {
        //significa eque ahora en buffer1 esta la salida y en buffer 2 está la llegada
        añadir_par(super,buffer1,buffer2);  //los añade o aumenta el contador
    }

    visualizar(super);
    return;

}

//ahora solo falta nomas una función que gaurde en el almacenamiento todos los datos,  es practicente identica a la de visualización
void guardar_datos(super_vec_strings* super,char* nom_archivo)
{
    FILE* archivo=fopen(nom_archivo,"w");
    if (archivo==NULL)
    {
        puts("ERROR AL ESCRIBIR AL ARCHIVO");
        exit(1);
    }

    fputs("SALIDA;LLEGADA;CANT_VIAJES\n",archivo); //el nombre de las columnas

    for (size_t i=0; i< super->cant_elem_principal;i++)
    {
        for (size_t j=0; j <super->vec_principal[i].cant_elem_secundaria;j++)
        {
            fprintf(archivo,"%s;%s;%zu\n",super->vec_principal[i].nombre,super->vec_principal[i].sub_estructura[j].nombre,super->vec_principal[i].sub_estructura[j].contador);
        }
    }
    fclose(archivo);
}

int main(void)
{
    super_vec_strings* super=crear_super_vec_strings();
    leer_archivo(super,"rutas_aleatorias.csv");
    visualizar(super);
    guardar_datos(super,"DATOS_ORDENADOS.csv");
    liberar_super(super);
    return 0;

}