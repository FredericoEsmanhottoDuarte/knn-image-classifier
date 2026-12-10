CFLAGS ?= -Wall -Wextra -Wpedantic -std=c11
LDLIBS += -lm

sources := $(wildcard *.c)
headers := $(wildcard *.h)
objects := $(sources:.c=.o)
sanitized_program := ../build/knn-sanitize
sanitizer_flags := -g -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer

.PHONY: tudo test debug limpa faxina

tudo: ../bin/knn

../bin/knn: knn
	mkdir -p ../bin
	cp knn ../bin/knn

knn: $(objects)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

$(objects): $(headers)

test: tudo
	sh ../tests/knn.sh ../bin/knn

debug: $(sanitized_program)
	ASAN_OPTIONS=detect_leaks=1 sh ../tests/knn.sh $(sanitized_program)

$(sanitized_program): $(sources) $(headers) Makefile
	mkdir -p ../build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(LDFLAGS) $(sanitizer_flags) -o $@ $(sources) $(LDLIBS)

# Remove object files.
limpa:
	rm -f *.o

# Remove all generated files.
faxina: limpa
	rm -f knn ../bin/knn $(sanitized_program)

