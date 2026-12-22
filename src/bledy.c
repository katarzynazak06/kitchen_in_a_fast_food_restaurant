//funckje bledow
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include "bledy.h"

void blad_krytyczny(const char *opis) {
    perror(opis);
    exit(EXIT_FAILURE);
}

void blad_ostrzezenie(const char *opis) {
    int zapisany_errno = errno; //perror moze zmienic errno
    perror(opis);
    errno = zapisany_errno;
}

void blad_danych(const char *opis) {
    fprintf(stderr, "Blad danych: %s\n", opis);
}