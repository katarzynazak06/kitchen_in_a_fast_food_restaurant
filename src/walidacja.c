//spr arg i limit proc
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/resource.h>
#include "common.h"
#include "walidacja.h"
#include "bledy.h"
#include "przepisy.h"

#define MIN_ARGUMENTOW 5//razem z nazwa programu
#define MAX_ARGUMENTOW 8

static void wypisz_uzycie(const char *nazwa) {
    fprintf(stderr, "Uzycie: %s P P1 P2 P3 [DOSTAWCY] [PRACOWNICY] [ZAMOWIENIA]\n", nazwa);
}

//tekst->liczbe z zakresu min-max
static int wczytaj_liczbe(const char *tekst, const char *nazwa, int min, int max, int *wynik) {
    char komunikat[200];
    char *koniec;
    long liczba;
    errno = 0;
    liczba = strtol(tekst, &koniec, 10);
    if (koniec == tekst || *koniec != '\0') {
        snprintf(komunikat, sizeof(komunikat), "%s: \"%.50s\" nie jest liczba calkowita", nazwa, tekst);
        blad_danych(komunikat);
        return -1;
    }

    if (errno == ERANGE || liczba < min || liczba > max) {
        snprintf(komunikat, sizeof(komunikat), "%s: \"%.50s\" jest spoza zakresu: %d-%d", nazwa, tekst, min, max);
        blad_danych(komunikat);
        return -1;
    }

    *wynik = (int)liczba;
    return 0;
}

int wczytaj_konfiguracje(int argc, char *argv[], Konfiguracja *konf) {
    static const char *nazwy[LICZBA_STANOWISK] = {"P1", "P2", "P3"};
    int bledy = 0;
    if (argc < MIN_ARGUMENTOW || argc > MAX_ARGUMENTOW) {
        blad_danych("Niepoprawna liczba argumentow.");
        wypisz_uzycie(argv[0]);
        return -1;
    }

    konf->dostawcy = 1;
    konf->pracownicy = 1;
    konf->zamowienia = 0;

    if (wczytaj_liczbe(argv[1], "P", minimalna_pojemnosc(), MAX_POJEMNOSC_MAGAZYNU, &konf->pojemnosc) == -1) {
        bledy++;
    }

    for (int i = 0; i < LICZBA_STANOWISK; i++) {
        if (wczytaj_liczbe(argv[i + 2], nazwy[i], 1, MAX_POJEMNIK, &konf->pojemniki[i]) == -1) {
            bledy++;
        }
    }

    if (argc > 5 && wczytaj_liczbe(argv[5], "DOSTAWCY", 1, MAX_DOSTAWCOW_NA_ZRODLO, &konf->dostawcy) == -1) {
        bledy++;
    }

    if (argc > 6 && wczytaj_liczbe(argv[6], "PRACOWNICY", 1, MAX_PRACOWNIKOW_NA_STANOWISKO, &konf->pracownicy) == -1) {
        bledy++;
    }

    if (argc > 7 && wczytaj_liczbe(argv[7], "ZAMOWIENIA", 0, MAX_ZAMOWIEN, &konf->zamowienia) == -1) {
        bledy++;
    }

    if (bledy > 0) {
        wypisz_uzycie(argv[0]);
        return -1;
    }

    return 0;
}

//2 to kierownik i obsluga
int liczba_procesow(const Konfiguracja *konf) {
    return 2 + LICZBA_ZRODEL * konf->dostawcy + LICZBA_STANOWISK * konf->pracownicy;
}

//procesy i watki dzialajace 
static int policz_uruchomione(void) {
    char polecenie[100];
    int liczba;
    int odczytane;
    FILE *potok;

    snprintf(polecenie, sizeof(polecenie),
             "ps -L -U %u -o lwp= | wc -l", (unsigned int)getuid());

    potok = popen(polecenie, "r");
    if (potok == NULL) {
        blad_ostrzezenie("popen");
        return -1;
    }

    odczytane = fscanf(potok, "%d", &liczba);
    if (pclose(potok) == -1) {
        blad_ostrzezenie("pclose");
        return -1;
    }

    if (odczytane != 1) {
        return -1;
    }

    return liczba;
}

int sprawdz_limit_procesow(const Konfiguracja *konf) {
    struct rlimit limit;
    char komunikat[200];
    int uruchomione;
    int nowe;

    if (getrlimit(RLIMIT_NPROC, &limit) == -1) {
        blad_ostrzezenie("getrlimit");
        return -1;
    }

    if (limit.rlim_cur == RLIM_INFINITY) {
        return 0;
    }

    uruchomione = policz_uruchomione();
    if (uruchomione <= 0) {
        blad_danych("nie udalo sie policzyc dzialajacych procesow");
        return -1;
    }

    nowe = liczba_procesow(konf) - 1 + DODATKOWE_WATKI_OBSLUGI;//kierownik juz dziala
    if ((rlim_t)(uruchomione + nowe) > limit.rlim_cur) {
        snprintf(komunikat, sizeof(komunikat),
                 "za duzo procesow: dziala %d, potrzeba %d nowych, limit %lu",
                 uruchomione, nowe, (unsigned long)limit.rlim_cur);
        blad_danych(komunikat);
        return -1;
    }

    return 0;
}


