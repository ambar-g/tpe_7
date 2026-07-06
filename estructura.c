typedef struct {

    /* fecha */

    int day;
    int month;
    int year;

    /* hora */

    int hour;
    int minute;
    int second;

    /* info del viaje */

    int duration;
    double miles;

    int pickup;
    int dropoff;

    /* info del pago */

    char payment[15];

    int hasTips;
    int hasTolls;
    int hasExtra;

    double fare;
    double total;

} Trip;  

//  ""main""
void principal(char* nom_archivo)
{


    FILE* archivo=fopen(nom_archivo);

    //Abrir y verificar que esté todo bien
    //---------------------------------------------------------

    //Leer el archivo en una pasada y pasarle la info a las funciones de los queryes


    while ( get_line(Trip info,FILE* archivo))  //una UNICA PASADA.  
    {
        //le llega la info en el fomato "Trip" cargada con toda la linea
        //acá tenés toda la info
        //lee toda la linea
        query1(Trip->incio);    //se le pasa la info en 
        query2(trip->precio);   
        query3(Trimp->etc...);
    }
        
    //los tres queries ya listos pero en memoria.
 
    //----------------------------------------------

    //Cerrar y guardar todo
    guardar_query1();  //pasarlos al amacenamiento en el 
    guardar_query2();
    guardar_querye3();

    fclose(archivo)
}