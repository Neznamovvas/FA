all: 2.2.o main.o tests.o
	gcc 2.2.o main.o tests.o -o 2.2.exe 
2.2.o: 2.2.c
	gcc -c 2.2.c -o 2.2.o
tests.o: tests.c
	gcc -c tests.c -o tests.o
main.o: main.c
	gcc -c main.c -o main.o