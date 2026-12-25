//opoznienia i losowanue
//mozna calkowicie wylaczyc przez KUCHNIA_CZAS=0
#include <errno.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include "bledy.h"
#include "czas.h"
#include "walidacja.h"

#define DOMYSLNY_PROCENT 100
#define MAX_PROCENT 1000
#define DOMYSLNY_ODBIOR_MS 200
#define MAX_ODBIOR_MS 60000
#define NS_W_SEKUNDZIE 1000000000LL //longlong
#define NS_W_MILISEKUNDZIE 1000000LL

static int procent_czasu = DOMYSLNY_PROCENT;
static int czas_odbioru = DOMYSLNY_ODBIOR_MS;

//jak nie ma zmiennejto wynik zachowuje wartosc domyslna
static int wczytaj_zmienna(const char *nazwa, int max, int *wynik) {
    const char *tekst = getenv(nazwa);
    if (tekst == NULL) {
        return 0;
    }
    return wczytaj_liczbe(tekst, nazwa, 0, max, wynik);
}

int wczytaj_czas(void) {
    int wynik=0;
    if (wczytaj_zmienna("KUCHNIA_CZAS", MAX_PROCENT, &procent_czasu) == -1) {
        wynik = -1;
    }

    //domyslny odbior skalowany; jak podany przez usera to nie
    czas_odbioru = DOMYSLNY_ODBIOR_MS*procent_czasu /100;

    if (wczytaj_zmienna("KUCHNIA_ODBIOR_MS", MAX_ODBIOR_MS, &czas_odbioru) == -1) {
        wynik = -1;
    }
    return wynik;
}

int pobierz_procent_czasu(void) {
    return procent_czasu;
}

int pobierz_czas_odbioru(void) {
    return czas_odbioru;
}

static void spij_ns(long long ns) {
    struct timespec czas;

    if (ns <= 0) {
        return;
    }

    czas.tv_sec = ns / NS_W_SEKUNDZIE;
    czas.tv_nsec = ns % NS_W_SEKUNDZIE;

    //EINTR - sygnal skraca czekanie zeby proces mogl szybko zareagowac
    if (nanosleep(&czas, NULL) == -1 && errno != EINTR) {
        blad_ostrzezenie("nanosleep");
    }
}

void czekaj_ms(int ms) {
    spij_ns(ms * NS_W_MILISEKUNDZIE * procent_czasu / 100);
}

void czekaj_dokladnie_ms(int ms) {
    spij_ns(ms * NS_W_MILISEKUNDZIE);
}

void inicjuj_losowanie(void) {
    //pid bo dzieki temu procesy z tej samej sekundy beda sie losowac inaczej
    srand((unsigned int)time(NULL) ^ (unsigned int)getpid());
}

//w wielowatkowym los tylko 1
int losuj(int min, int max) {
    if (min >= max) {
        return min;
    }

    return min + rand() % (max - min + 1);
}
