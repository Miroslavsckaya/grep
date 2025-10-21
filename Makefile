CC=gcc
FLAGS=-Wall -Werror -Wextra -std=c11


grep: grep.o grep_lib.o
	$(CC) $(FLAGS) grep.o grep_lib.o -o grep

grep.o: grep.c
	$(CC) $(FLAGS) -c grep.c

grep_lib.o: grep_lib.c grep_lib.h
	$(CC) $(FLAGS) -c grep_lib.c
	
clean:
	rm *.o grep

rebuild: clean grep