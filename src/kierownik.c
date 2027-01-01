/* Kierownik 
proces glowny symulacji kuchni
docelowo: tworzy zasoby ipc, uruchamia pozostale procesy,
przyjmuje polecenia 1-4 i sprzata po zakonczeniu pracy 
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include "czas.h"
#include "bledy.h"
#include "ipc.h"
#include "logi.h"
#include "magazyn.h"
#include "procesy.h"
#include "przepisy.h"
#include "walidacja.h"

static Pamiec *pamiec = NULL;

//wywolywana automatycznie przez exit i return z main
static void posprzataj(void) {
    zamknij_logi();
    odlacz_pamiec(pamiec);
    pamiec = NULL;
    usun_pamiec();
    usun_semafory();
    usun_kolejke();
}

static void wypisz_konfiguracje(const Konfiguracja *konf){
    printf("[KIEROWNIK] Magazyn: P=%d\n", konf->pojemnosc);
    printf("[KIEROWNIK] Pojemniki: P1=%d, P2=%d, P3=%d\n",
           konf->pojemniki[0], konf->pojemniki[1], konf->pojemniki[2]);
    printf("[KIEROWNIK] Dostawcy na zrodlo: %d, pracownicy na stanowisko: %d\n",
           konf->dostawcy, konf->pracownicy);
    printf("[KIEROWNIK] Procesy razem: %d\n", liczba_procesow(konf));
    if (konf->zamowienia == 0) {
        printf("[KIEROWNIK] Zamowienia: bez limitu\n");
    } else {
        printf("[KIEROWNIK] Zamowienia: %d\n", konf->zamowienia);
    }
    printf("[KIEROWNIK] Opoznienia: %d%%, odbior dania: %d ms\n", pobierz_procent_czasu(), pobierz_czas_odbioru());
}

int main(int argc, char *argv[])
{
    Konfiguracja konf;

    if (wczytaj_konfiguracje(argc, argv, &konf) == -1) {
        return EXIT_FAILURE;
    }

    if (wczytaj_czas() == -1) {
        return EXIT_FAILURE;
    }
    
    if (sprawdz_limit_procesow(&konf) == -1) {
        return EXIT_FAILURE;
    }

    //najpierw rejestr sprzątania, potem tworzenie zasobow
    if (atexit(posprzataj) != 0) {
        blad_danych("nie udalo sie zarejestrowac sprzatania");
        return EXIT_FAILURE;
    }

    utworz_pamiec();
    pamiec = dolacz_pamiec();
    pamiec->konf = konf;
    ustaw_limity(pamiec);
    utworz_semafory(pamiec);
    utworz_kolejke();
    otworz_logi("KIEROWNIK", 1);

    loguj_wazne("Start, PPID=%d", (int)getppid());
    wypisz_konfiguracje(&pamiec->konf);
    printf("[KIEROWNIK] Menu:\n");
    wypisz_menu();
    printf("[KIEROWNIK] Limity skladnikow w magazynie:\n");
    wypisz_limity(pamiec);
    fflush(stdout);

    if (uruchom_pule(&konf) == -1) {
        loguj_wazne("Nie udalo sie uruchomic procesow, zamykam symulacje");
        zakoncz_procesy();
        czekaj_na_procesy();
        return EXIT_FAILURE;
    }
    
    //tymczasowo symulacja trwa 3s
    czekaj_dokladnie_ms(3000);
    zakoncz_procesy();

    czekaj_na_procesy();
    loguj_stan(pamiec);

    loguj_wazne("Koniec pracy");

    return EXIT_SUCCESS;
}