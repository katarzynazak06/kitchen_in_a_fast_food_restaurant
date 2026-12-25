//skalowane opoznienia i los.
#ifndef CZAS_H
#define CZAS_H

//kuchnia_czas i kuchnia_odbior_ms
int wczytaj_czas(void);
int pobierz_procent_czasu(void);
int pobierz_czas_odbioru(void);

void czekaj_ms(int ms);//przeskalowane przez kuchnia_czas
void czekaj_dokladnie_ms(int ms);//bez skalowania
//wywolac raz na poczatku kazdego procesu z losowaniem
void inicjuj_losowanie(void);

int losuj(int min, int max);

#endif // CZAS_H