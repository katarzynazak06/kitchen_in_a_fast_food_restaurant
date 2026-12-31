CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -g -Iinclude

PROGRAMY = kierownik dostawca pracownik obsluga
MODULY = src/bledy.c src/czas.c src/ipc.c src/logi.c src/magazyn.c src/przepisy.c src/walidacja.c
NAGLOWKI = $(wildcard include/*.h)

all: $(PROGRAMY)

kierownik: src/kierownik.c src/procesy.c $(MODULY) $(NAGLOWKI)
	$(CC) $(CFLAGS) src/kierownik.c src/procesy.c $(MODULY) -o $@

dostawca pracownik obsluga: %: src/%.c $(MODULY) $(NAGLOWKI)
	$(CC) $(CFLAGS) $< $(MODULY) -o $@

clean:
	rm -f $(PROGRAMY)

.PHONY: all clean