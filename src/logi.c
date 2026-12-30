//zapis przebiegu symulacji do pliku i na ekran
#include <errno.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>
#include <sys/types.h>
#include <time.h>
#include <unistd.h>
#include "bledy.h"
#include "czas.h"
#include "ipc.h"
#include "logi.h"

#define PLIK_LOGU "symulacja.log"
#define PRAWA_PLIKU 0600
#define MIN_PROCENT_EKRANU 10 //jak <10 to szczegóły idą tylko do pliku

static int plik = -1; //-1 = log zamknięty
static char nazwa[32];

void otworz_logi(const char *kto, int wyczysc) {
    int flagi = O_WRONLY | O_CREAT | O_APPEND | O_CLOEXEC;
    if (wyczysc) {
        flagi |= O_TRUNC;
    }

    snprintf(nazwa, sizeof(nazwa), "%s", kto);
    plik = open(PLIK_LOGU, flagi, PRAWA_PLIKU);
    if (plik == -1) {
        blad_krytyczny("open " PLIK_LOGU);
    }
}

static void zapisz(int deskryptor, const char *tekst, size_t dlugosc) {
    ssize_t wynik;
    do {
        wynik = write(deskryptor, tekst, dlugosc);
    } while (wynik == -1 && errno == EINTR);

    if (wynik == -1) {
        blad_ostrzezenie("write");
    }
}

static void zapisz_linie(int na_ekran, const char *format, va_list argumenty) {
    char tresc[400];
    char linia[512];
    char godzina[16];
    struct timespec teraz;
    struct tm czas;
    int dlugosc;
    if (plik == -1) {
        return;
    }

    vsnprintf(tresc, sizeof(tresc), format, argumenty);
    //czas pobierany w sekcji zeby linie byly ulozone chronologicznie
    zablokuj(SEM_LOGI);
    clock_gettime(CLOCK_REALTIME, &teraz);
    localtime_r(&teraz.tv_sec, &czas);
    strftime(godzina, sizeof(godzina), "%H:%M:%S", &czas);
    dlugosc = snprintf(linia, sizeof(linia), "%s.%03ld [%s %d] %s\n", godzina, teraz.tv_nsec / 1000000, nazwa, (int)getpid(), tresc);
    zapisz(plik, linia, (size_t)dlugosc);
    if (na_ekran) {
        zapisz(STDOUT_FILENO, linia, (size_t)dlugosc);
    }

    odblokuj(SEM_LOGI);
}

void loguj(const char *format, ...) {
    va_list argumenty;
    va_start(argumenty, format);
    zapisz_linie(pobierz_procent_czasu() >= MIN_PROCENT_EKRANU, format, argumenty);
    va_end(argumenty);
}

void loguj_wazne(const char *format, ...) {
    va_list argumenty;
    va_start(argumenty, format);
    zapisz_linie(1, format, argumenty);
    va_end(argumenty);
}

void zamknij_logi(void) {
    if (plik == -1) {
        return;
    }

    if (close(plik) == -1) {
        blad_ostrzezenie("close");
    }

    plik = -1;
}
