all: proyecto
proyecto:
	rm -rf time.txt
	gcc pro.c -o pro -lpthread
	./pro
clear:
	rm -rf pro proyecto.o 
depuracion:
	gcc pro.c -o pro -lpthread -g
	gdb ./pro
