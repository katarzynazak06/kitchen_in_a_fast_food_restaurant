/* Kierownik 
proces glowny symulacji kuchni
docelowo: tworzy zasoby ipc, uruchamia pozostale procesy,
przyjmuje polecenia 1-4 i sprzata po zakonczeniu pracy 
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include "bledy.h"
#include "przepisy.h"

#define MIN_ARGUMENTOW 5
#define MAX_ARGUMENTOW 8

static void wypisz_uzycie(const char *nazwa) {
    fprintf(stderr, "Uzycie: %s P P1 P2 P3 [DOSTAWCY] [PRACOWNICY] [ZAMOWIENIA]\n", nazwa);
}


int main(int argc, char *argv[]) {
    if (argc < MIN_ARGUMENTOW || argc > MAX_ARGUMENTOW) {
        blad_danych("Niepoprawna liczba argumentow.");
        wypisz_uzycie(argv[0]);
        return EXIT_FAILURE;
    }

    printf("[KIEROWNIK] Start. PID=%d, PPID=%d\n", (int)getpid(), (int)getppid());
    printf("[KIEROWNIK] Menu:\n");
    wypisz_menu();
    printf("[KIEROWNIK] Minimalna pojemnosc magazynu: %d\n", minimalna_pojemnosc());
    printf("[KIEROWNIK] Koniec pracy.\n");

    return EXIT_SUCCESS;
}