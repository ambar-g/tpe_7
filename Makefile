CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c23 -fsanitize=address -g
TARGET = taxi
FRONT = main.c
BACK = taxiCDT.c

taxiNYC:
$(COMPILER) -DNYC $(FLAGS) -o $(TARGET)NYC $(FRONT) $(BACK)

taxiCHI:
$(COMPILER) -DCHI $(FLAGS) -o $(TARGET)CHI $(FRONT) $(BACK)