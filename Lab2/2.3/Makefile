all: 2.3.o main.o tests.o
	gcc 2.3.o main.o tests.o -o 2.3.exe 
2.3.o: 2.3.c
	gcc -c 2.3.c -o 2.3.o
main.o: main.c
	gcc -c main.c -o main.o
tests.o: tests.c
	gcc -c tests.c -o tests.o