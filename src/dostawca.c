//dostarcza skladniki z JEDNEGO zrodla
//uruchamiany przez kierownika ./dostawca ZRODLO
#include <stdio.h>
#include <stdlib.h>
#include "bledy.h"
#include "czas.h"
#include "ipc.h"
#include "logi.h"
#include "magazyn.h"
#include "walidacja.h"

//czas przywozu 1 sztuki skladnika
#define MIN_DOSTAWA_MS 100
#define MAX_DOSTAWA_MS 300

int main(int argc, char *argv[]) {
    Pamiec *pamiec;
    char nazwa[32];
    int zrodlo;

    if (argc != 2) {
        blad_danych("uzycie: dostawca ZRODLO (uruchamia kierownik)");
        return EXIT_FAILURE;
    }

    if (wczytaj_liczbe(argv[1], "ZRODLO", 1, LICZBA_ZRODEL, &zrodlo) == -1 ||
        wczytaj_czas() == -1) {
        return EXIT_FAILURE;
    }

    otworz_ipc();
    pamiec = dolacz_pamiec();
    snprintf(nazwa, sizeof(nazwa), "DOSTAWCA %d", zrodlo);
    otworz_logi(nazwa, 0);
    inicjuj_losowanie();

    loguj("Start, pojemnosc magazynu: %d", pamiec->konf.pojemnosc);
    while (1) {
        czekaj_ms(losuj(MIN_DOSTAWA_MS, MAX_DOSTAWA_MS));
        //spi gdy wszystkie skladniki tego zrodla sa pelne
        if (opusc(SEM_MIEJSCE_ZRODLA + zrodlo - 1) == -1) {
            continue; //przerwane sygnalem
        }
        przyjmij_dostawe(pamiec, zrodlo);
    }
    loguj("Koniec");

    zamknij_logi();
    odlacz_pamiec(pamiec);

    return EXIT_SUCCESS;
}