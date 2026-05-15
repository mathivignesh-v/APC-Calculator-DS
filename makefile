calc.exe: main.o add.o mul.o sub.o div.o apc.o
	gcc -o calc.exe main.o add.o mul.o sub.o div.o apc.o

main.o: main.c
	gcc -c main.c

add.o: add.c
	gcc -c add.c

sub.o: sub.c
	gcc -c sub.c

mul.o: mul.c
	gcc -c mul.c

div.o: div.c
	gcc -c div.c

apc.o: apc.c
	gcc -c apc.c

clean:
	rm -f *.exe *.o