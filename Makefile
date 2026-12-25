.PHONY: all clean start graph

all: laba3

clean:
	rm -f laba3 *.o

start: laba3
	./laba3

graph: laba3
	./laba3 --test
	.venv/bin/python3 graph.py

laba3: main.o queue.o sort.o input.o test.o
	gcc main.o queue.o sort.o test.o input.o -o laba3

main.o: main.c queue.h sort.h input.h test.h
	gcc -c main.c

queue.o: queue.c queue.h
	gcc -c queue.c

sort.o: sort.c sort.h queue.h
	gcc -c sort.c

input.o: input.c input.h queue.h
	gcc -c input.c

test.o: test.c test.h queue.h sort.h
	gcc -c test.c