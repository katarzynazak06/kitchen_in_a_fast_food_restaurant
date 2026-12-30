//losuje zamowienia i odbiera gotowe dania
//uruchamiany przez kierownik
#include <stdlib.h>
#include "czas.h"
#include "ipc.h"
#include "logi.h"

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
    czekaj_ms(losuj(500, 1500));
    loguj("Koniec");

    zamknij_logi();
    odlacz_pamiec(pamiec);

    return EXIT_SUCCESS;
}