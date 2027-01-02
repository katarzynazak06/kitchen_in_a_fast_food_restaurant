#include <stdio.h>
#include <stdlib.h>
#include "bledy.h"
#include "czas.h"
#include "logi.h"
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

//losuje skladnik zrodla ktory ma wolne miejsce (-1 brak)
static int wylosuj_skladnik(const Pamiec *pamiec, int zrodlo) {
    int kandydaci[LICZBA_SKLADNIKOW];
    int ile = 0;
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        if (SKLADNIKI[i].zrodlo == zrodlo && pamiec->sztuki[i] < pamiec->limity[i]) {
            kandydaci[ile] = i;
            ile++;
        }
    }
    if (ile == 0) {
        return -1;
    }
    return kandydaci[losuj(0, ile - 1)];
}

void przyjmij_dostawe(Pamiec *pamiec, int zrodlo) {
    int skladnik;
    zablokuj(SEM_MAGAZYN);
    skladnik = wylosuj_skladnik(pamiec, zrodlo);
    if (skladnik == -1) {
        //sem obiecal miejsce wiec to oznacza blad w programie
        odblokuj(SEM_MAGAZYN);
        blad_danych("semafor miejsc nie zgadza sie ze stanem magazynu");
        exit(EXIT_FAILURE);
    }

    pamiec->sztuki[skladnik]++;
    pamiec->dostarczone[skladnik]++;
    pamiec->zajete += SKLADNIKI[skladnik].rozmiar;
    loguj("Dostawa: %s %d/%d, magazyn %d/%d", SKLADNIKI[skladnik].nazwa, pamiec->sztuki[skladnik], pamiec->limity[skladnik], pamiec->zajete, pamiec->konf.pojemnosc);
    odblokuj(SEM_MAGAZYN);
    //dopiero teraz skladnik jest dostepny dla pracownikow
    podnies(SEM_SKLADNIK + skladnik, 1);
}

void loguj_stan(const Pamiec *pamiec){
    int niezgodne = 0;
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        loguj_wazne("Stan: %s %d/%d, dostarczono %d, zuzyto %d", SKLADNIKI[i].nazwa, pamiec->sztuki[i],
                    pamiec->limity[i], pamiec->dostarczone[i], pamiec->zuzyte[i]);
        if (pamiec->dostarczone[i] - pamiec->zuzyte[i] != pamiec->sztuki[i]) {
            niezgodne++;
        }
    }
    loguj_wazne("Stan: magazyn %d/%d", pamiec->zajete, pamiec->konf.pojemnosc);
    loguj_wazne("Bilans skladnikow: %s", niezgodne == 0 ? "poprawny" : "NIEZGODNY");
}

void wydaj_skladniki(Pamiec *pamiec, const Zamowienie *zamowienie) {
    const OpisDania *danie = &DANIA[zamowienie->danie];
    zablokuj(SEM_MAGAZYN);
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        pamiec->sztuki[i] -= danie->sklad[i];
        pamiec->zuzyte[i] += danie->sklad[i];
        pamiec->zajete -= danie->sklad[i] * SKLADNIKI[i].rozmiar;
    }
    loguj("Pobrano skladniki: zamowienie %d, %s, magazyn %d/%d", zamowienie->numer, danie->nazwa, pamiec->zajete, pamiec->konf.pojemnosc);
    odblokuj(SEM_MAGAZYN);
    //zwolnilo sie miejsce wiec budzimy dostawcow tych skladnikow
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        if (danie->sklad[i] > 0) {
            podnies(SEM_MIEJSCE_ZRODLA + SKLADNIKI[i].zrodlo - 1, danie->sklad[i]);
        }
    }
}

