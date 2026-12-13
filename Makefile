.PHONY: all clean start

all: laba3

clean:
	rm -f laba3 *.o

start: laba3
	./laba3

laba3: main.o queue.o sort.o input.o
	gcc main.o queue.o sort.o input.o -o laba3

main.o: main.c queue.h sort.h input.h
	gcc -c main.c

queue.o: queue.c queue.h
	gcc -c queue.c

sort.o: sort.c sort.h queue.h
	gcc -c sort.c

input.o: input.c input.h queue.h
	gcc -c input.c