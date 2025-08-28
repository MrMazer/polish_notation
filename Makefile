CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror

all: graph

graph: parser.o stack.o polish_notation.o draw.o 
	$(CC) $(CFLAGS) graph.c parser.o stack.o polish_notation.o draw.o -lm

parser.o:
	$(CC) $(CFLAGS) -c parser.c

stack.o:
	$(CC) $(CFLAGS) -c stack.c

polish_notation.o:
	$(CC) $(CFLAGS) -c polish_notation.c

draw.o:
	$(CC) $(CFLAGS) -D_USE_MATH_DEFINES -c draw.c -lm

clean:
	rm -rf *.o
	rm -rf a.out

rebuild:
	clean all
