CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -g -Iinclude

PROGRAMY = kierownik
MODULY = src/bledy.c src/czas.c src/ipc.c src/logi.c src/przepisy.c src/walidacja.c
NAGLOWKI = include/bledy.h include/common.h include/czas.h include/ipc.h include/logi.h include/przepisy.h include/walidacja.h

all: $(PROGRAMY)

kierownik: src/kierownik.c $(MODULY) $(NAGLOWKI)
	$(CC) $(CFLAGS) src/kierownik.c $(MODULY) -o $@

clean:
	rm -f $(PROGRAMY)

.PHONY: all clean