//uruchamianie  i konczenie procesow potomnych
//tylko kierownik uzywa
#ifndef PROCESY_H
#define PROCESY_H

#include "walidacja.h"

int uruchom_pule(const Konfiguracja *konf);//0 v -1 jak zabraknie procesow
void zakoncz_procesy(void);///sigterm do wszystkich procesow
void czekaj_na_procesy(void);//na zakonczenie wszystkich potomnych

#endif