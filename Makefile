CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -g -Iinclude

PROGRAMY = kierownik
MODULY = src/bledy.c src/przepisy.c
NAGLOWKI = include/bledy.h include/common.h include/przepisy.h

all: $(PROGRAMY)

kierownik: src/kierownik.c $(MODULY) $(NAGLOWKI)
	$(CC) $(CFLAGS) src/kierownik.c $(MODULY) -o $@

clean:
	rm -f $(PROGRAMY)

.PHONY: all clean