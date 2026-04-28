all: mojbash

mojbash: main.o mycat.o mytouch.o myls.o
	gcc main.o mycat.o mytouch.o myls.o -o mojbash

main.o: main.c
	gcc -c main.c

mycat.o: mycat.c
	gcc -c mycat.c

mytouch.o: mytouch.c
	gcc -c mytouch.c

myls.o: myls.c
	gcc -c myls.c

clean:
	rm *.o mojbash
