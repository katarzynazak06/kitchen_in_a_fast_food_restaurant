//IPC wspólne dla wszystkich procesów
#ifndef IPC_H
#define IPC_H

#include "common.h"
#include "przepisy.h"
#include "walidacja.h"

//zawartosc pamieci dzielonej
typedef struct {
    Konfiguracja konf;//po starcie tylko do odczytu
    int limity[LICZBA_SKLADNIKOW];//max sztuk /stałe po starcie
    int sztuki[LICZBA_SKLADNIKOW];//sztuki w magazynie
    int dostarczone[LICZBA_SKLADNIKOW];//liczniik do bilansu w testach
    int zuzyte[LICZBA_SKLADNIKOW];//liczniik do bilansu w testach
    int zajete;//zajete jednostki magazynu /0-p
    int dania[LICZBA_STANOWISK];//gotowe dania w pojemnikach
} Pamiec;

//tworzy segment i wywoluje tylko kierownik
void utworz_pamiec(void);
//dolacza segment do procesu i zwraca jego adres
Pamiec *dolacz_pamiec(void);
//odlacza segment od procesu i dane pozostaja
void odlacz_pamiec(Pamiec *pamiec);
//usuwa segment z systemu i wywoluje tylko kierownik
void usun_pamiec(void);

enum {
    SEM_MAGAZYN = 0,
    SEM_LOGI = 1,
    SEM_MIEJSCE_ZRODLA = 2,
    SEM_SKLADNIK = SEM_MIEJSCE_ZRODLA + LICZBA_ZRODEL,
    SEM_POJEMNIK_WOLNE = SEM_SKLADNIK + LICZBA_SKLADNIKOW,
    SEM_POJEMNIK_DANIA = SEM_POJEMNIK_WOLNE + LICZBA_STANOWISK,
    LICZBA_SEMAFOROW = SEM_POJEMNIK_DANIA + LICZBA_STANOWISK
};

//tworzy i ustawia zbior semaforow i wywoluje tylko kierownik
void utworz_semafory(const Pamiec *pamiec);
void usun_semafory(void);
//sekcja krytyczna i/o
void zablokuj(int nr);
void odblokuj(int nr);
//czeka na zasob; 0 v -1 jak sygnal przerwie czekanie
int opusc(int nr);
//ile sztuk zasobu i budzi czekajace procesy
void podnies(int nr, int ile);

//zamowienie przesylane kolejka komunikatow
typedef struct {
    long typ;//nr stanowiska 1-3
    int numer;//kolejny nr zamowienia
    int danie;//wartosc z enum danie
} Zamowienie;

//tworzy i usuwa kolejke i wywoluje tylko kierownik
void utworz_kolejke(void);
void usun_kolejke(void);

//0 v -1 jak sygnal przerwie czekanie
int wyslij_zamowienie(const Zamowienie *zamowienie);
int odbierz_zamowienie(int stanowisko, Zamowienie *zamowienie);

//otwiera zasoby utworzone przez kierownik, dla potomnych
void otworz_ipc(void);

//rezerwuje naraz wszystkie skladniki dania albo zadnego (0 v 1 jesli przerwane sygnelem czekanie)
int opusc_skladniki(const int *sklad);

#endif