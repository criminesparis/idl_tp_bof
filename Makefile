CC ?= cc
CFLAGS ?= -Wall -Wextra -g
LDLIBS ?= -lz
ETAPE ?= 6

bof: bof.c sha1.c util.c sha1.h util.h
	$(CC) $(CFLAGS) -o $@ bof.c sha1.c util.c $(LDLIBS)

# Compare bof à Git sur les tests des étapes 1 à ETAPE: make check ETAPE=3
check: bof
	python3 tests/run.py ./bof $(ETAPE)

clean:
	rm -rf bof bof.dSYM tests/tmp

.PHONY: check clean
