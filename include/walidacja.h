//wczyt. i spr. danych od usera
#ifndef WALIDACJA_H
#define WALIDACJA_H
#include "common.h"

typedef struct {
    int pojemnosc;//p
    int pojemniki[LICZBA_STANOWISK];//P1,2,3
    int dostawcy;//na 1 zrodlo
    int pracownicy;//na 1 stanowisko
    int zamowienia;
} Konfiguracja;

//0 ok a -1 blad
int wczytaj_konfiguracje(int argc, char *argv[], Konfiguracja *konf);
int sprawdz_limit_procesow(const Konfiguracja *konf);
//liczba wszystkich proc. razewm z kierownikiem
int liczba_procesow(const Konfiguracja *konf);

#endif // WALIDACJA_H