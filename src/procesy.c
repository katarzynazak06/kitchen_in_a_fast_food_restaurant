//uruchamianie i konczenie procesow potomnych
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include "bledy.h"
#include "logi.h"
#include "procesy.h"

//pidy w kolejnosci dostawcy.praconicy.obsluga / 0 - zakonczony
static pid_t *pidy = NULL;
static int liczba_pidow = 0;

static int uruchom(const char *sciezka, int numer) {
    char argument[16];
    pid_t pid;
    snprintf(argument, sizeof(argument), "%d", numer);
    pid = fork();
    if (pid == -1) {
        blad_ostrzezenie("fork");
        return -1;
    }

    if (pid == 0) {
        //proces potomny zamienia się w inny program
        execl(sciezka, sciezka, argument, (char *)NULL);
        //to gdy execl się nie udał
        //_exit a nie exit: dziecko nie może usunąć zasobów IPC
        blad_ostrzezenie(sciezka);
        _exit(127);
    }

    //proces macierzysty
    pidy[liczba_pidow] = pid;
    liczba_pidow++;
    return 0;
}

//uruchamia po tyle samo kopii programu dla numerow od 1 do numery
static int uruchom_grupe(const char *sciezka, int numery, int kopie) {
    for (int numer = 1; numer <= numery; numer++) {
        for (int i = 0; i < kopie; i++) {
            if (uruchom(sciezka, numer) == -1) {
                return -1;
            }
        }
    }
    return 0;
}

int uruchom_pule(const Konfiguracja *konf) {
    pidy = calloc((size_t)liczba_procesow(konf), sizeof(pid_t));
    if (pidy == NULL) {
        blad_ostrzezenie("calloc");
        return -1;
    }

    if (uruchom_grupe("./dostawca", LICZBA_ZRODEL, konf->dostawcy) == -1 || 
        uruchom_grupe("./pracownik", LICZBA_STANOWISK, konf->pracownicy) == -1 || 
        uruchom_grupe("./obsluga", 1, 1) == -1) {
        return -1;
    }

    return 0;
}

void zakoncz_procesy(void) {
    for (int i = 0; i < liczba_pidow; i++) {
        if (pidy[i] > 0 && kill(pidy[i], SIGTERM) == -1) {
            blad_ostrzezenie("kill");
        }
    }
}

//po wait nr może dostać obcy proces wiec go zapominamy
static void usun_pid(pid_t pid) {
    for (int i = 0; i < liczba_pidow; i++) {
        if (pidy[i] == pid) {
            pidy[i] = 0;
            return;
        }
    }
}

//0 - poprawnie/ 1 - z bledem
static int sprawdz_koniec(pid_t pid, int status) {
    if (WIFEXITED(status) && WEXITSTATUS(status) == 0) {
        return 0;
    }
    if (WIFSIGNALED(status)) {
        loguj_wazne("Proces %d zakonczyl sygnal %d",
                    (int)pid, WTERMSIG(status));
    } else {
        loguj_wazne("Proces %d zakonczyl sie z kodem %d",
                    (int)pid, WEXITSTATUS(status));
    }
    return 1;
}

void czekaj_na_procesy(void) {
    int zakonczone = 0;
    int bledne = 0;
    int status;
    while (1) {
        pid_t pid = wait(&status); //spi az jakies dziecko sie skonczy
        if (pid == -1) {
            if (errno == EINTR) {
                continue;
            }

            if (errno != ECHILD) { //ECHILD = nie ma juz dzieci
                blad_ostrzezenie("wait");
            }
            break;
        }

        usun_pid(pid);
        zakonczone++;
        bledne += sprawdz_koniec(pid, status);
    }

    loguj_wazne("Zakonczone procesy: %d, w tym z bledem: %d", zakonczone, bledne);
    free(pidy);
    pidy = NULL;
    liczba_pidow = 0;
}