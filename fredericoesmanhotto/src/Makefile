# These targets are commands, not files.
.PHONY: tudo limpa faxina

# Compile all source files and copy the program to bin.
tudo:
	gcc -Wall -Wextra -Wpedantic -std=c11 -c *.c
	gcc *.o -o knn -lm
	mkdir -p ../bin
	cp knn ../bin/knn

# Remove object files.
limpa:
	rm -f *.o

# Remove all generated files.
faxina: limpa
	rm -f knn ../bin/knn

