//przygotowuje dania na 1 stanowisku
//uruchamiany przez kierownik ./pracownik STANOWISKO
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
    int stanowisko;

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
    czekaj_ms(losuj(500, 1500));
    loguj("Koniec");

    zamknij_logi();
    odlacz_pamiec(pamiec);

    return EXIT_SUCCESS;
}