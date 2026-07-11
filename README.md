# TP FINAL 1Q2026 - PROGRAMACIÓN IMPERATIVA

---

## Archivos

    - Frontend:
        - `main.c`: Contiene la función principal del programa. Inicializa las estructuras necesarias,
        configura los índices de los archivos CSV según el dataset utilizado (NYC o Chicago),
        carga las zonas y viajes mediante los loaders, genera los archivos de salida de las
        queries en formato CSV y HTML, y finalmente libera la memoria utilizada.
        - `csvLoader.c`: Implementa las funciones encargadas de leer los archivos CSV de zonas y viajes. Procesa cada registro, adapta el formato según el dataset (Nueva York o Chicago) y carga la información en los TAD correspondientes (zonesADT y statsADT).
        -  `csvLoader.h`: Declara las funciones para cargar los archivos CSV, además de las enumeraciones que indican la posición de cada campo dentro de los archivos de entrada y las constantes utilizadas durante la lectura.
        - `csvWriter.c`: Implementa las funciones encargadas de generar los archivos CSV de salida correspondientes a las tres queries, obteniendo la información almacenada en statsADT y escribiéndola con el formato requerido.
        - `csvWriter.h`: Declara las funciones utilizadas para escribir en archivos CSV los resultados de las tres queries.
        - `HTMLExporter/export.c`: Implementa las funciones encargadas de generar los archivos HTML correspondientes a las tres consultas, obteniendo la información almacenada en statsADT y presentándola en tablas.
        - `HTMLExporter/export.h`: Declara las funciones utilizadas para exportar en formato HTML los resultados de las tres queries.
        
    - Back-end:
        - `zonesADT.c`: Implementa el TAD encargado de almacenar y administrar la información de las zonas geográficas. Permite crear y liberar la estructura, cargar nuevas zonas desde el archivo CSV, ordenar las zonas por su identificador y realizar búsquedas eficientes mediante búsqueda binaria. Además, permite obtener los datos asociados a una zona a partir de su ID, indicando su nombre, barrio y si pertenece o no a la ciudad.
        - `zonesADT.h`: Define las operaciones de creación, liberación, carga de zonas, finalización de la estructura y consulta de información de una zona mediante su identificador.
        - `statsADT.c`: Implementa el TAD encargado de procesar y almacenar las estadísticas obtenidas a partir de los viajes cargados.
        Contiene las estructuras internas necesarias para resolver las tres queries del programa y administra dinámicamente la información recopilada.
        Permite agregar viajes al sistema, actualizando las estadísticas correspondientes: cantidad de viajes entre zonas (Query 1), viajes más largos por zona de origen (Query 2) y promedios horarios por barrio de distintos cargos adicionales (Query 3).
        Además, implementa las funciones de consulta que permiten obtener los resultados de cada query y liberar la memoria utilizada.
        -  `statsADT.h`: Declara el TAD `statsADT`, la estructura `TripData` utilizada para ingresar información de viajes y las estructuras de salida de cada consulta (`Query1Row`, `Query2Row` y `Query3Row`). Define las operaciones públicas para crear y liberar el TAD, agregar viajes y obtener los resultados procesados por cada una de las queries.


## Compilación

    El proyecto se compila utilizando `make`, que configura automáticamente las opciones de compilación y genera los ejecutables para cada dataset.

    Se generan los siguientes ejecutables:
        - taxiNYC
        - taxiCHI

    Las especificaciones de compilación (compilador, flags, archivos fuente y opciones de cada ejecutable) se encuentran detalladas en el `Makefile`.
    
## Ejecución

    El programa se ejecuta indicando como argumentos los archivos CSV de viajes y zonas:

        ./taxiNYC <archivo_trips.csv> <archivo_zones.csv>

    para ejecutar la versión correspondiente a los datos de New York, o:

        ./taxiCHI <archivo_trips.csv> <archivo_zones.csv>

    para ejecutar la versión correspondiente a los datos de Chicago.

    También se encuentran disponibles los comandos definidos en el `Makefile`:

        make run-nyc

        make run-chi

        Durante la ejecución se generan automáticamente los archivos de salida correspondientes a las queries:

            query1.csv
            query2.csv
            query3.csv

        y sus respectivas versiones en formato HTML:

            query1.html
            query2.html
            query3.html

### Notas

    El programa soporta los formatos de datos correspondientes a NYC y Chicago mediante compilaciones separadas. 
    Las diferencias entre ambos datasets se manejan durante la carga de datos según la configuración utilizada en la compilación.


## Autores

- Micaela Salanitri: msalanitri@itba.edu.ar
- Valentino Falczuk: vfalczuk@itba.edu.ar
- Ámbar Gastaminza: agastaminza@itba.edu.ar