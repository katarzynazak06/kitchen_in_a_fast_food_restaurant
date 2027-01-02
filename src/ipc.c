//tworzenie, dolaczanie i usuwanie zasobow ipc
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/sem.h>
#include <sys/shm.h>
#include <sys/types.h>
#include "bledy.h"
#include "ipc.h"
#include "magazyn.h"

#define SCIEZKA_KLUCZA "."
#define PROJEKT_PAMIEC 'P'
#define PROJEKT_SEMAFORY 'S'
#define PROJEKT_KOLEJKA 'K'
#define ROZMIAR_ZAMOWIENIA (sizeof(Zamowienie) - sizeof(long))
#define PRAWA_IPC 0600 //odczyt i zapis tylko dla wlasciciela

static int id_pamieci = -1;//-1 = nie mamy segmentu
static int id_semaforow = -1;
static int id_kolejki = -1;

union semun{
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

static key_t utworz_klucz(int projekt) {
    key_t klucz = ftok(SCIEZKA_KLUCZA, projekt);
    if (klucz == -1) {
        blad_krytyczny("ftok");
    }

    return klucz;
}

//wspolna obsluga nieudanego tworzenia zasobu ipc
static void zakoncz_blad_tworzenia(const char *funkcja) {
    blad_ostrzezenie(funkcja);
    if (errno == EEXIST) {
        blad_danych("symulacja juz dziala albo zostaly stare zasoby IPC (sprawdz: ipcs, usun: ipcrm -m ID, -s ID lub -q ID)");
    }
    exit(EXIT_FAILURE);
}

void utworz_pamiec(void) {
    //IPC_EXCL -blad jesli segment juz istnieje
    id_pamieci = shmget(utworz_klucz(PROJEKT_PAMIEC), sizeof(Pamiec), IPC_CREAT | IPC_EXCL | PRAWA_IPC);
    if (id_pamieci == -1) {
        zakoncz_blad_tworzenia("shmget");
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

void utworz_semafory(const Pamiec *pamiec) {
    unsigned short wartosci[LICZBA_SEMAFOROW] = {0};
    union semun arg;
    id_semaforow = semget(utworz_klucz(PROJEKT_SEMAFORY), LICZBA_SEMAFOROW, IPC_CREAT | IPC_EXCL | PRAWA_IPC);
    if (id_semaforow == -1) {
        zakoncz_blad_tworzenia("semget");
    }

    wartosci[SEM_MAGAZYN] = 1;
    wartosci[SEM_LOGI] = 1;
    for (int i = 0; i < LICZBA_ZRODEL; i++) {
        wartosci[SEM_MIEJSCE_ZRODLA + i] = (unsigned short)wolne_miejsca_zrodla(pamiec, i + 1);
    }
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        wartosci[SEM_SKLADNIK + i] = (unsigned short)pamiec->sztuki[i];
    }
    for (int i = 0; i < LICZBA_STANOWISK; i++) {
        wartosci[SEM_POJEMNIK_WOLNE + i] = (unsigned short)pamiec->konf.pojemniki[i];
    }

    arg.array = wartosci;
    if (semctl(id_semaforow, 0, SETALL, arg) == -1) {
        blad_krytyczny("semctl SETALL");
    }
}

void usun_semafory(void) {
    if (id_semaforow == -1) {
        return;
    }

    if (semctl(id_semaforow, 0, IPC_RMID) == -1) {
        blad_ostrzezenie("semctl IPC_RMID");
    }
    id_semaforow = -1;
}

//jedna operacja semaforowa i zwraca -1 tylko po przerwaniu sygnalem
static int zmien_semafor(int nr, int zmiana, int flagi) {
    struct sembuf operacja;
    operacja.sem_num = (unsigned short)nr;
    operacja.sem_op = (short)zmiana;
    operacja.sem_flg = (short)flagi;
    if (semop(id_semaforow, &operacja, 1) == -1) {
        if (errno == EINTR) {
            return -1;
        }
        blad_krytyczny("semop");
    }
    return 0;
}

//while nie busy waiting bo semop usypia proces a petla powtarza sie tylko po przerwaniu sygnalem
//SEM_UNDO -gdy proces zginie w sekcji to system sam odda semafor
void zablokuj(int nr) {
    while (zmien_semafor(nr, -1, SEM_UNDO) == -1) {
        //przerwane sygnalem - ponawiamy czekanie
    }
}

void odblokuj(int nr) {
    while (zmien_semafor(nr, 1, SEM_UNDO) == -1) {
        //przerwane sygnalem - ponawiamy
    }
}

int opusc(int nr) {
    return zmien_semafor(nr, -1, 0);
}

void podnies(int nr, int ile) {
    while (zmien_semafor(nr, ile, 0) == -1) {
        //przerwane sygnalem - ponawiamy
    }
}

void utworz_kolejke(void) {
    id_kolejki = msgget(utworz_klucz(PROJEKT_KOLEJKA), IPC_CREAT | IPC_EXCL | PRAWA_IPC);
    if (id_kolejki == -1) {
        zakoncz_blad_tworzenia("msgget");
    }
}

void usun_kolejke(void) {
    if (id_kolejki == -1) {
        return;
    }
    if (msgctl(id_kolejki, IPC_RMID, NULL) == -1) {
        blad_ostrzezenie("msgctl IPC_RMID");
    }
    id_kolejki = -1;
}

int wyslij_zamowienie(const Zamowienie *zamowienie) {
    //0 -przy pelnej kolejce proces spi az zwolni sie miejsce
    if (msgsnd(id_kolejki, zamowienie, ROZMIAR_ZAMOWIENIA, 0) == -1) {
        if (errno == EINTR) {
            return -1;
        }
        blad_krytyczny("msgsnd");
    }
    return 0;
}

int odbierz_zamowienie(int stanowisko, Zamowienie *zamowienie) {
    //pobiera najstarsze zamowienie tylko dla podanego stanowiska
    if (msgrcv(id_kolejki, zamowienie, ROZMIAR_ZAMOWIENIA,
               stanowisko, 0) == -1) {
        if (errno == EINTR) {
            return -1;
        }
        blad_krytyczny("msgrcv");
    }
    return 0;
}

void otworz_ipc(void) {
    //bez IPC_CREAT zasoby musza juz istniec
    id_pamieci = shmget(utworz_klucz(PROJEKT_PAMIEC), sizeof(Pamiec), 0);
    if (id_pamieci == -1) {
        blad_krytyczny("shmget (najpierw uruchom kierownika)");
    }
    id_semaforow = semget(utworz_klucz(PROJEKT_SEMAFORY), LICZBA_SEMAFOROW, 0);
    if (id_semaforow == -1) {
        blad_krytyczny("semget");
    }
    id_kolejki = msgget(utworz_klucz(PROJEKT_KOLEJKA), 0);
    if (id_kolejki == -1) {
        blad_krytyczny("msgget");
    }
}

int opusc_skladniki(const int *sklad) {
    struct sembuf operacje[LICZBA_SKLADNIKOW];
    size_t ile = 0;
    for (int i = 0; i < LICZBA_SKLADNIKOW; i++) {
        if (sklad[i] > 0) {
            operacje[ile].sem_num = (unsigned short)(SEM_SKLADNIK + i);
            operacje[ile].sem_op = (short)-sklad[i];
            operacje[ile].sem_flg = 0;
            ile++;
        }
    }
    
    //wszystkie operacje naraz -brak 1 skladnika = nie bierze nic
    if (semop(id_semaforow, operacje, ile) == -1) {
        if (errno == EINTR) {
            return -1;
        }
        blad_krytyczny("semop skladniki");
    }
    return 0;
}