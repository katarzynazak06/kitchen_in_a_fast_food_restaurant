//dane o skladnikach i daniach
#include "przepisy.h"
#include <stdio.h>

const OpisSkladnika SKLADNIKI[LICZBA_SKLADNIKOW] = {
    [BULKA] = {"bulka", 1, 1},
    [BULKA_WEGANSKA] = {"bulka weganska", 1, 1},
    [KOTLET_WOLOWY] = {"kotlet wolowy", 1, 2},
    [FILET_Z_KURCZAKA] = {"filet z kurczaka", 1, 2},
    [BOCZEK] = {"chrupiacy boczek", 3, 2},
    [SOS] = {"sos", 2, 3},
    [SOS_BBQ] = {"sos BBQ", 2, 3},
    [SER_CHEDDAR] = {"ser cheddar", 3, 3},//cheddar nie mial zrodla wiec dopisalam do 3
    [KOTLET_ROSLINNY] = {"kotlet roslinny", 1, 4},
    [DODATKI_WARZYWNE] = {"dodatki warzywne", 2, 4}
};

const OpisDania DANIA[LICZBA_DAN] = {
    [HAMBURGER] = {"hamburger", 1, {[BULKA] = 1, [KOTLET_WOLOWY] = 1, [SOS] = 1, [DODATKI_WARZYWNE] = 1}},
    [CHEESEBURGER] = {"cheeseburger", 1, {[BULKA] = 1, [KOTLET_WOLOWY] = 1, [SOS] = 1, [DODATKI_WARZYWNE] = 1, [SER_CHEDDAR] = 1}},
    [BURGER_PREMIUM] = {"burger premium", 1, {[BULKA] = 1, [KOTLET_WOLOWY] = 1, [SOS_BBQ] = 1, [DODATKI_WARZYWNE] = 1, [BOCZEK] = 1}},
    [KANAPKA_Z_DROBIEM] = {"kanapka z drobiem", 2, {[BULKA] = 1, [FILET_Z_KURCZAKA] = 1, [SOS] = 1, [DODATKI_WARZYWNE] = 1}},
    [BURGER_WEGETARIANSKI] = {"burger wegetarianski", 3, {[BULKA] = 1, [KOTLET_ROSLINNY] = 1, [SOS_BBQ] = 1, [DODATKI_WARZYWNE] = 1}},
    [BURGER_WEGANSKI] = {"burger weganski", 3, {[BULKA_WEGANSKA] = 1, [KOTLET_ROSLINNY] = 1, [SOS_BBQ] = 1, [DODATKI_WARZYWNE] = 1}}
};

int minimalna_pojemnosc(void) {
    int suma = 0;
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        suma += SKLADNIKI[i].rozmiar;
    }
    return suma;
}

void wypisz_menu(void) {
    for (int d = 0; d < LICZBA_DAN; d++) {
        const char *separator = "";
        printf( "  stanowisko %d | %s: ", DANIA[d].stanowisko, DANIA[d].nazwa);
        for (int s = 0; s < LICZBA_SKLADNIKOW; s++) {
            if (DANIA[d].sklad[s] > 0) {
                printf("%s%s", separator, SKLADNIKI[s].nazwa);
                separator = ", ";
            }
        }
        printf("\n");
    }
}
