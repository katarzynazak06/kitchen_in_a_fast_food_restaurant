CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -g

PROGRAMY = kierownik

all: $(PROGRAMY)

kierownik: src/kierownik.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(PROGRAMY)

.PHONY: all clean