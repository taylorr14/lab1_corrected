CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

program: main.o types.o vector.o dynamic_array.o tests.o
	$(CC) $(CFLAGS) -o program main.o types.o vector.o dynamic_array.o tests.o

main.o: main.c types.h vector.h dynamic_array.h field_info.h
	$(CC) $(CFLAGS) -c main.c

types.o: types.c types.h field_info.h
	$(CC) $(CFLAGS) -c types.c

vector.o: vector.c vector.h dynamic_array.h field_info.h
	$(CC) $(CFLAGS) -c vector.c

dynamic_array.o: dynamic_array.c dynamic_array.h field_info.h
	$(CC) $(CFLAGS) -c dynamic_array.c

tests.o: tests.c types.h vector.h dynamic_array.h field_info.h
	$(CC) $(CFLAGS) -c tests.c

clean:
	rm -f *.o program

run: program
	./program

.PHONY: clean run
