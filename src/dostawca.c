//dostarcza skladniki z JEDNEGO zrodla
//uruchamiany przez kierownika ./dostawca ZRODLO
#include <stdio.h>
#include <stdlib.h>
#include "bledy.h"
#include "czas.h"
#include "ipc.h"
#include "logi.h"
#include "walidacja.h"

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
    czekaj_ms(losuj(500, 1500));
    loguj("Koniec");

    zamknij_logi();
    odlacz_pamiec(pamiec);

    return EXIT_SUCCESS;
}