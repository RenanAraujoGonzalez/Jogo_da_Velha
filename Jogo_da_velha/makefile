ALL: main

main: main.o usuario.o logicas.o maquina.o
	gcc -g main.o usuario.o logicas.o maquina.o -o main -lncurses

main.o: main.c usuario.h logicas.h maquina.h
	gcc -g -c main.c

usuario.o: usuario.c usuario.h logicas.h
	gcc -g -c usuario.c

logicas.o: logicas.c logicas.h
	gcc -g -c logicas.c

maquina.o: maquina.c maquina.h logicas.h
	gcc -g -c maquina.c
	
clean:
	rm -f *.o main