//przepisy - skladniki i dania
#ifndef PRZEPISY_H
#define PRZEPISY_H

typedef enum {
    BULKA,
    BULKA_WEGANSKA,
    KOTLET_WOLOWY,
    FILET_Z_KURCZAKA,
    BOCZEK,
    SOS,
    SOS_BBQ,
    SER_CHEDDAR,
    KOTLET_ROSLINNY,
    DODATKI_WARZYWNE,
    LICZBA_SKLADNIKOW
} Skladnik;

typedef enum {
    HAMBURGER,
    CHEESEBURGER,
    BURGER_PREMIUM,
    KANAPKA_Z_DROBIEM,
    BURGER_WEGETARIANSKI,
    BURGER_WEGANSKI,
    LICZBA_DAN
} Danie;

typedef struct {
    const char *nazwa;
    int rozmiar;//jednostki zajmowane w magazynie
    int zrodlo;//nr dostawcy 1-4
} OpisSkladnika;

typedef struct {
    const char *nazwa;
    int stanowisko;//nr stanowiska 1-3
    int sklad[LICZBA_SKLADNIKOW];//ile sztuk kazdego sklasd.
} OpisDania;

extern const OpisSkladnika SKLADNIKI[LICZBA_SKLADNIKOW];
extern const OpisDania DANIA[LICZBA_DAN];

int minimalna_pojemnosc(void);//miejsce potrzebne na 1 sztuke skladnika

void wypisz_menu(void);

#endif // PRZEPISY_H