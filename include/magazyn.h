//zasady przechowywania skladnikow
#ifndef MAGAZYN_H
#define MAGAZYN_H

#include "ipc.h"

//dzieli pojemnosc P miedzy skladniki i wywolujetylko kierownik
void ustaw_limity(Pamiec *pamiec);
void wypisz_limity(const Pamiec *pamiec);
//ile sztuk moze jeszcze dostarczyc zrodlo o nr 1-4
int wolne_miejsca_zrodla(const Pamiec *pamiec, int zrodlo);

//dopisuje 1 sztuke losowego skladnika danego zrodla
//wczesniej trzeba opuscic semafor SEM_MIEJSCE_ZRODLA
void przyjmij_dostawe(Pamiec *pamiec, int zrodlo);
//zapisuje w logu koncowy stan magazynu
void loguj_stan(const Pamiec *pamiec);

//zdejmuje ze stanu skladniki zamowionego dania 
//wczesniej trzeba je zarezerwowac fun. opusc_skladniki
void wydaj_skladniki(Pamiec *pamiec, const Zamowienie *zamowienie);

#endif