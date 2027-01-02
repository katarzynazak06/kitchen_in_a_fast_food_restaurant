//przygotowuje dania na 1 stanowisku
//uruchamiany przez kierownik ./pracownik STANOWISKO
#include <stdio.h>
#include <stdlib.h>
#include "bledy.h"
#include "czas.h"
#include "ipc.h"
#include "logi.h"
#include "magazyn.h"
#include "przepisy.h"
#include "walidacja.h"

//czas przygotowania 1 dania
#define MIN_DANIE_MS 500
#define MAX_DANIE_MS 1500

int main(int argc, char *argv[]) {
    Pamiec *pamiec;
    char nazwa[32];
    int stanowisko;
    Zamowienie zamowienie;

    if (argc != 2) {
        blad_danych("uzycie: pracownik STANOWISKO (uruchamia kierownik)");
        return EXIT_FAILURE;
    }

    if (wczytaj_liczbe(argv[1], "STANOWISKO", 1, LICZBA_STANOWISK, &stanowisko) == -1 || wczytaj_czas() == -1) {
        return EXIT_FAILURE;
    }

    otworz_ipc();
    pamiec = dolacz_pamiec();
    snprintf(nazwa, sizeof(nazwa), "PRACOWNIK %d", stanowisko);
    otworz_logi(nazwa, 0);
    inicjuj_losowanie();

    loguj("Start, pojemnik na %d dan", pamiec->konf.pojemniki[stanowisko - 1]);
    while (1) {
        //spi jak nie ma zamowien dla tego stanowiska
        if (odbierz_zamowienie(stanowisko, &zamowienie) == -1) {
            continue;
        }
        //spi az beda wszystkie skladniki dania
        while (opusc_skladniki(DANIA[zamowienie.danie].sklad) == -1) {
            //przerwane sygnalem i trzeba czekac dalej
        }
        wydaj_skladniki(pamiec, &zamowienie);
        czekaj_ms(losuj(MIN_DANIE_MS, MAX_DANIE_MS));
        loguj("Gotowe: zamowienie %d, %s", zamowienie.numer, DANIA[zamowienie.danie].nazwa);
    }

    loguj("Koniec");

    zamknij_logi();
    odlacz_pamiec(pamiec);

    return EXIT_SUCCESS;
}