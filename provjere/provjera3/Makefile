all: main.o helpers.o constants.o
	gcc main.o helpers.o constants.o -o snake

main.o: main.c
	gcc -c main.c

helpers.o: helpers.c
	gcc -c helpers.c

constants.o: constants.c
	gcc -c constants.c

clean: snake
	rm snake *.o
