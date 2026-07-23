ALL: main

main: main.o usuario.o logicas.o
	gcc main.o usuario.o logicas.o -o main -lncurses

main.o: main.c usuario.h logicas.h
	gcc -c main.c

usuario.o: usuario.c usuario.h logicas.h
	gcc -c usuario.c

logicas.o: logicas.c logicas.h
	gcc -c logicas.c

clean:
	rm -f *.o main