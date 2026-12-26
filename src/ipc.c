//tworzenie, dolaczanie i usuwanie zasobow ipc
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>
#include "bledy.h"
#include "ipc.h"

#define SCIEZKA_KLUCZA "."
#define PROJEKT_PAMIEC 'P'
#define PRAWA_IPC 0600 //odczyt i zapis tylko dla wlasciciela

static int id_pamieci = -1;//-1 = nie mamy segmentu

static key_t utworz_klucz(int projekt) {
    key_t klucz = ftok(SCIEZKA_KLUCZA, projekt);
    if (klucz == -1) {
        blad_krytyczny("ftok");
    }

    return klucz;
}

void utworz_pamiec(void) {
    //IPC_EXCL -blad jesli segment juz istnieje
    id_pamieci = shmget(utworz_klucz(PROJEKT_PAMIEC), sizeof(Pamiec), IPC_CREAT | IPC_EXCL | PRAWA_IPC);
    if (id_pamieci == -1) {
        blad_ostrzezenie("shmget");
        if (errno == EEXIST) {
            blad_danych("symulacja juz dziala albo zostal stary segment (sprawdz: ipcs -m, usun: ipcrm -m ID)");
        }
        exit(EXIT_FAILURE);
    }
}

Pamiec *dolacz_pamiec(void) {
    void *adres = shmat(id_pamieci, NULL, 0);
    if (adres == (void *)-1) {
        blad_krytyczny("shmat");
    }
    return adres;
}

void odlacz_pamiec(Pamiec *pamiec) {
    if (pamiec != NULL && shmdt(pamiec) == -1) {
        blad_ostrzezenie("shmdt");
    }
}

void usun_pamiec(void) {
    if (id_pamieci == -1) {
        return;//ten proces nie utworzył segmentu
    }
    if (shmctl(id_pamieci, IPC_RMID, NULL) == -1) {
        blad_ostrzezenie("shmctl IPC_RMID");
    }
    id_pamieci = -1;
}