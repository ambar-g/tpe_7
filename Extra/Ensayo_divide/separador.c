#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
//Primero una función para ver cuantos elementos únicos hay y devolver 
//la cantidad total que hay


//lista doblemente enlazada    NULL<--A <-->B<-->C<-->D....-->NULL

// typedef char elemType;  //en este caso
typedef struct nodo
{   
    char* elem;  //string de hasta 10 caracteres
    struct nodo* der;
    struct nodo* izq;
}nodo;

typedef struct supernodo
{
    struct nodo* primero;
    struct nodo* ultimo;
    int cant_elementos;
}supernodo;


supernodo* crear_supernodo(void)
{
    return calloc(1,sizeof(supernodo));  //todo inicializado en 0/NULL
}


void añadir_elem(supernodo* super,char* elem)  //añade el elemto y suma la cantidad de elementos independientes
{
    if (super->cant_elementos==0)
    {   
        nodo* temp=malloc(sizeof(nodo));  //reserva el espacio, ahora a copiarlos
        if (temp==NULL)
          {
            exit(1);  //error
          }
        // temp->elem=elem; 
        temp->elem=strdup(elem);
        temp->der=NULL;
        temp->izq=NULL;   //nodo único, el primero
        super->primero=temp;
        super->ultimo=temp;
        super->cant_elementos++;
        return;
    }
    if (strcmp(elem,super->primero->elem) < 0)   //elem < super->primero->elem
    {
        nodo* temp=malloc(sizeof(nodo));
        if (temp==NULL)
            {
            exit(1);  //error
            }
        // temp->elem=elem;  
        temp->elem=strdup(elem);
        temp->izq=NULL;
        temp->der=super->primero;
        super->primero->izq=temp;
        super->primero=temp;          //  actualizar la cabeza
        super->cant_elementos++;
        return;
    }
    if (strcmp(elem,super->ultimo->elem)>0)  //elem > super->ultimo->elem
    {
        nodo* temp=malloc(sizeof(nodo));
        if (temp==NULL)
        {
            exit(1);  //error
        }
        // temp->elem=elem;  
        temp->elem=strdup(elem);
        temp->der=NULL;
        temp->izq=super->ultimo;
        super->ultimo->der=temp;
        super->ultimo=temp;           // actualizar la cola
        super->cant_elementos++;
        return;
    }
    //ahora hay que buscarlo,  veo por si es mas rápido hacer por derecha o izquierda

    //se presume que son aproximadamente continuos los datos entre su menor y mayor
    int izq=abs(strcmp(elem,super->primero->elem));  //elem- super->primero->elem
    int der=abs(strcmp(elem,super->ultimo->elem));  //elem- super->ultimo->elem

    if (izq <= der)  //está mas cerca de la izquierda
    {
        if (izq==0)
        {
            //ya estaba,  era el primero
            return;
        }
        nodo* previo=super->primero;
        nodo* actual=previo->der;  //el nodo actual y el anterior.   Busco el primer elemento que sea o igual o menor super actual

        while(actual!=NULL) 
        {
            int num=strcmp(elem,actual->elem);
            if (num==0)  //ya estaba en la lista.  
            {
                return;
            }
            if (num< 0)  //elem < actual->elem
            {
                //hay que sumarlo y aumentar la cantida de elementos (es menor y se inserta por izquiera de actual y der de previo)
                nodo* temp=malloc(sizeof(nodo));
                if (temp==NULL)
                {
                    exit(1);  //error
                }
                // temp->elem=elem;  
                temp->elem=strdup(elem);
                temp->der=actual;  
                temp->izq=previo;
                previo->der=temp;
                actual->izq=temp;  //se hizo la conexión
                super->cant_elementos++;  //se actualiza la cantidad
                return;
            }
            // avanazo
            previo=actual;
            actual=actual->der;
        }  
    }
    else    //está mas cerca de la derecha
    {
        if (der==0)
        {
            return; //ya estaba, era el último
        }
        nodo* previo=super->ultimo;
        nodo* actual=previo->izq;  //el nodo actual y el anterior.   Busco el primer elemento que sea o igual o menor super actual
        while(actual!=NULL) 
        {
            int num=strcmp(elem,actual->elem);
            if (num==0)  //ya estaba en la lista.  
            {
                return;
            }
            if (num>0)  //elem > actual->elem  hay que insertarlo a la dercha de actual e izquiera de previo
            {
              nodo* temp=malloc(sizeof(nodo));
              if (temp==NULL)
              {
                exit(1);  //error
              }
              // temp->elem=elem;  
              temp->elem=strdup(elem);
              temp->der=previo;
              temp->izq=actual;
              actual->der=temp;
              previo->izq=temp;
              super->cant_elementos++;
              return;

            }
            // avanazo
            previo=actual;
            actual=actual->izq;
        }  
    }

    return; // aunque nunca debería llegar hasya este punto
}

void visualizar_supernodo(supernodo* super)  //visualiza el nodo
{
    //imprime todos los contenidos del supernodo;
    puts("");
    printf("Hay %d elementos distintos\n",super->cant_elementos);
    puts("De izquierda a derecha son:");

    nodo* actual=super->primero;
    while(actual!=NULL)
    {
        printf("%s\n",actual->elem);
        actual=actual->der;  //lo avanza
    }
}


void liberar_supernodo(supernodo* super)
{
    if (super==NULL)
    {
        return;
    }
    nodo* actual=super->primero;
    while(actual!=NULL)
    {
        nodo* temp=actual;
        actual=actual->der;
        free(temp->elem);
        free(temp);
    }

    free(super);
    return;
}

//se llama la función añadir_elem linea por linea (se le pasa la primera columna como "elem"),  así se consigue que supernodo te diga tanto la cantidad
//de elementos únicos como los "captura" en forma de lista para después acceder a ellos y crear nuevos archivos

void leer_archivo(char* nom_archivo)
{
    //extrae la información del archivo y la carga en el supernodo
    supernodo* super=crear_supernodo();
    FILE* archivo=fopen(nom_archivo,"r");

   if (super==NULL || archivo==NULL)
    {
    puts("ERROR");
    if (archivo!=NULL) fclose(archivo);
    if (super!=NULL) liberar_supernodo(super);
    return;
    }
    //ambos pudieron ser abiertos ahora a extraer información
    char buffer[100];
    fgets(buffer,sizeof(buffer),archivo);  //se salta los nombres
    //ahora ya archivo está en el primer renglón de data pura

    char c1[20];
    char c2[20];

    while( fscanf(archivo," %19[^;];%19[^\n]",c1,c2)==2 )
    {
        añadir_elem(super,c1);  //se fija la cantidad de elementos distintos
    }

    //ya salidos solo queda cerrar y observar la lista
    fclose(archivo);
    visualizar_supernodo(super);
    liberar_supernodo(super);

    return;
}

int main(void)
{
   leer_archivo("data.csv");  //carga al supernodo con toda la info de los primeros
    return 0;
}