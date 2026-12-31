//zasady przechowywania skladnikow
#ifndef MAGAZYN_H
#define MAGAZYN_H

#include "ipc.h"

//dzieli pojemnosc P miedzy skladniki i wywolujetylko kierownik
void ustaw_limity(Pamiec *pamiec);
void wypisz_limity(const Pamiec *pamiec);
//ile sztuk moze jeszcze dostarczyc zrodlo o nr 1-4
int wolne_miejsca_zrodla(const Pamiec *pamiec, int zrodlo);

#endif