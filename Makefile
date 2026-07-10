CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c23 -fsanitize=address -g -I./front-end -I./back-end -I./back-end/querys
FRONT = front-end/main.c front-end/csvLoader.c front-end/csvWriter.c
BACK = back-end/zonesADT.c back-end/statsADT.c
QUERIES = back-end/querys/common_functions/bin_search.c back-end/querys/query1.c back-end/querys/query2.c back-end/querys/query3.c

LIBS = -lm

ARGS_NYC = back-end/csv/tripsNYC_1m.csv back-end/csv/zonesNYCv2.csv
ARGS_CHI = back-end/csv/tripsCHI_1m.csv back-end/csv/zonesCHI.csv

.PHONY: all

all: taxiNYC taxiCHI

# Compilación

taxiNYC:
	$(CC) $(CFLAGS) -DNYC -o taxiNYC $(FRONT) $(BACK) $(QUERIES) $(LIBS)

taxiCHI:
	$(CC) $(CFLAGS) -DCHI -o taxiCHI $(FRONT) $(BACK) $(QUERIES) $(LIBS)

# Ejecución

run-nyc: taxiNYC
	./taxiNYC $(ARGS_NYC)

run-chi: taxiCHI
	./taxiCHI $(ARGS_CHI)