CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c23 -fsanitize=address -g -I./front-end -I./back-end
FRONT = front-end/main.c front-end/csvLoader.c
BACK = back-end/zonesADT.c

taxiNYC:
	$(CC) $(CFLAGS) -DNYC -o taxiNYC $(FRONT) $(BACK)

taxiCHI:
	$(CC) $(CFLAGS) -DCHI -o taxiCHI $(FRONT) $(BACK)