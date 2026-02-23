CC = gcc
CFLAGS = -O2 -Wall -ansi -pedantic

all: encoder decoder

encoder: encoder.o
	$(CC) -o encoder.bin encoder.o $(CFLAGS)

encoder.o:

decoder:
	$(CC) -o decoder.bin decoder.o $(CFLAGS)

decoder.o:

clean:
	$(RM) encoder.o decoder.o

