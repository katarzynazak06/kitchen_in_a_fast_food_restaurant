//losuje zamowienia i odbiera gotowe dania
//uruchamiany przez kierownik
#include <stdlib.h>
#include "czas.h"
#include "ipc.h"
#include "logi.h"
#include "przepisy.h"

int main(void) {
    Pamiec *pamiec;

    if (wczytaj_czas() == -1) {
        return EXIT_FAILURE;
    }

    otworz_ipc();
    pamiec = dolacz_pamiec();
    otworz_logi("OBSLUGA", 0);
    inicjuj_losowanie();

    loguj("Start, zamowienia do przyjecia: %d", pamiec->konf.zamowienia);
    //tymczasowy generator zamowien
    int ile = pamiec->konf.zamowienia > 0 ? pamiec->konf.zamowienia : 30;
    for (int i = 1; i <= ile; i++) {
        Zamowienie zamowienie;
        zamowienie.numer = i;
        zamowienie.danie = losuj(0, LICZBA_DAN - 1);
        zamowienie.typ = DANIA[zamowienie.danie].stanowisko;
        while (wyslij_zamowienie(&zamowienie) == -1) {
            //przerwane sygnalem - ponawiamy
        }
    }
    loguj("Koniec");

    zamknij_logi();
    odlacz_pamiec(pamiec);

    return EXIT_SUCCESS;
}