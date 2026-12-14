CC=gcc
CFLAGS=-Wvla -Wextra -Werror

all: master atom activator feeding

master: master.c common.h
	$(CC) $(CFLAGS) -o master master.c

atom: atom.c common.h atom.h
	$(CC) $(CFLAGS) -o atom atom.c

activator: activator.c common.h activator.h
	$(CC) $(CFLAGS) -o activator activator.c

feeding: feeding.c common.h feeding.h
	$(CC) $(CFLAGS) -o feeding feeding.c

clean:
	rm -f master atom activator feeding
