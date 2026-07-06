#include <stdio.h>
#include <stdlib.h>
#include <math.h>
//Primero una función para ver cuantos elementos únicos hay y devolver 
//la cantidad total que hay


//lista doblemente enlazada    NULL<--A <-->B<-->C<-->D....-->NULL

typedef elemType char;  //en este caso
typedef struct nodo
{   
    elemType elem;
    struct nodo* der;
    struct nodo* izq;
}nodo;

typedef struct supernodo
{
    struct nodo* primero;
    struct nodo* ultimo;
    int cant_elem;
}supernodo;


supernodo* crear_supernodo(void)
{
    return calloc(1,sizeof(supernodo));  //todo inicializado en 0/NULL
}


void añadir_elem(supernodo* super,elemType elem)  //añade el elemto y suma la cantidad de elementos independientes
{
    if (super->cant_elem==0)
    {   
        nodo* temp=malloc(sizeof(nodo));
        temp->elem=elem;
        temp->der=NULL;
        temp->izq=NULL;   //nodo único, el primero
        super->primero=temp;
        super->ultimo=temp;
        super->cant_elem++;
        return;
    }
    //ahora hay que buscarlo,  veo por si es mas rápido hacer por derecha o izquierda

    //se presume que son aproximadamente continuos los datos entre su menor y mayor
    int izq=abs(elem- super->primero->elem);
    int der=abs(elem- super->ultimo->elem);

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
            if (actual->elem==elem)  //ya estaba en la lista.  
            {
                return;
            }
            if (elem < actual->elem)
            {
                //hay que sumarlo y aumentar la cantida de elementos (es menor y se inserta por izquiera de actual y der de previo)
                nodo* temp=malloc(sizeof(nodo));
                temp->elem=elem;
                temp->der=actual;  
                temp->izq=previo;
                previo->der=temp;
                actual->izq=temp;  //se hizo la conexión
                super->cant_elem++;  //se actualiza la cantidad
                return;
            }
            // avanazo
            previo=actual;
            actual=actual->der;
        }  
        //está al final de todo.
        nodo* temp=malloc(sizeof(nodo));
        temp->elem=elem;
        temp->izq=super->ultimo;
        temp->der=NULL;
        super->ultimo->der=temp;  //ya está conectado
        super->ultimo=temp;
        super->cant_elementos++;
        return;

    }
    else    //está mas cerca de la derecha
    {
        if (der==0)
        {
            return 0; //ya estaba, era el último
        }
        nodo* previo=super->ultimo;
        nodo* actual=previo->izq;  //el nodo actual y el anterior.   Busco el primer elemento que sea o igual o menor super actual


        while(actual!=NULL) 
        {
            if (actual->elem==elem)  //ya estaba en la lista.  
            {
                return;
            }
            if (elem > actual->elem)  //hay que insertarlo a la dercha de actual e izquiera de previo
            {
              nodo* temp=malloc(sizeof(nodo));
              temp->elem=elem;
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
        //si sale es porque está a la izquierda de todo
        nodo* temp=malloc(sizeof(nodo));
        temp->elem=elem;
        temp->der=super->primero;
        temp->izq=NULL;
        super->primero->izq=temp;  //conectado y actualizado super
        super->cant_elementos++;
        return;


    }

    return; // aunque nunca debería llegar hasya este punto

}

void visualizador_supernodo(supernodo super)
{
    //imprime todos los contenidos del supernodo;
    puts("");
    printf("Hay %d elementos distintos",super->cant_elementos);
    puts("De izquierda a derecha son:");

    nodo* actual=super->primero;
    while(actual!=NULL)
    {
        fprintf("%c\n",actual->elem);
        actual=actual->der;  //lo avanza
    }

}




//se llama la función añadir_elem linea por linea (se le pasa la primera columna como "elem"),  así se consigue que supernodo te diga tanto la cantidad
//de elementos únicos como los "captura" en forma de lista para después acceder a ellos y crear nuevos archivos

void leer_archivo(FILE* archivo,char* nom_archivo)
{
    //extrae la información del archivo y la carga en el supernodo
    supernodo* super=crear_supernodo();
    archivo=fopen(nom_archivo,"r");

    if (super==NULL || archivo==NULL)
    {
        puts("ERROR");
        return;
    }
    //ambos pudieron ser abiertos ahora a extraer información
    char buffer[100];
    fgets(buffer,sizeof(buffer),archivo);  //se salta los nombres
    //ahora ya archivo está en el primer renglón de data pura

    char c1,c2;

    while( fscanf(archivo,"%c;%c\n",&c1,&c2)==2 )
    {
        añadir_elem(super,c1);  //se fija la cantidad de elementos distintos
    }

    //ya salidos solo queda cerrar y observar la lista
    fclose(archivo);





    return;
}