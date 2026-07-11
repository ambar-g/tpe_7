CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c23 -fsanitize=address -g -I./front-end -I./front-end/htmlExporter -I./back-end
FRONT = front-end/main.c front-end/csvLoader.c front-end/csvWriter.c front-end/htmlExporter/htmlExporter.c front-end/htmlExporter/htmlTable.c
BACK = back-end/zonesADT.c back-end/statsADT.c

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