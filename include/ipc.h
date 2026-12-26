//IPC wspólne dla wszystkich procesów
#ifndef IPC_H
#define IPC_H

#include "common.h"
#include "przepisy.h"
#include "walidacja.h"

//zawartosc pamieci dzielonej
typedef struct {
    Konfiguracja konf;//po starcie tylko do odczytu
    int sztuki[LICZBA_SKLADNIKOW];//sztuki w magazynie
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

#endif