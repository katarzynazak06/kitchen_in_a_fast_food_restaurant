#include <stdio.h>
#include "magazyn.h"
#include "przepisy.h"

void ustaw_limity(Pamiec *pamiec) {
    int zestaw = minimalna_pojemnosc();
    int reszta = pamiec->konf.pojemnosc % zestaw;
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        pamiec->limity[i] = pamiec->konf.pojemnosc / zestaw;
    }
    //skladniki o rozm. 1 zawsze sie mieszcza wiec petla sie konczy
    while (reszta>0) {
        for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
            if (SKLADNIKI[i].rozmiar <= reszta) {
                pamiec->limity[i]++;
                reszta -= SKLADNIKI[i].rozmiar;
            }
        }
    }
}

void wypisz_limity(const Pamiec *pamiec) {
    int razem = 0;
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        int jednostki = pamiec->limity[i] * SKLADNIKI[i].rozmiar;
        printf("  %s: %d szt. (%d jedn.)\n", SKLADNIKI[i].nazwa, pamiec->limity[i], jednostki);
        razem += jednostki;
    }
    printf("  razem: %d z %d jednostek\n", razem, pamiec->konf.pojemnosc);
}

int wolne_miejsca_zrodla(const Pamiec *pamiec, int zrodlo) {
    int wolne = 0;
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        if (SKLADNIKI[i].zrodlo == zrodlo) {
            wolne += pamiec->limity[i] - pamiec->sztuki[i];
        }
    }

    return wolne;
}