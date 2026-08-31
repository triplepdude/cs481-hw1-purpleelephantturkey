GCC = gcc
CFLAGS = --std=c99
WARNINGS = -Wall -Werror

all: graysh

graysh: graysh.c
	$(GCC) -o $@ $< $(CFLAGS) $(WARNINGS)

clean:
	rm -rf *.o graysh
