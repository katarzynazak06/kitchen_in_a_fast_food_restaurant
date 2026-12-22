//obsluga bledow dla wszystkich programow
#ifndef BLEDY_H
#define BLEDY_H

//nie mozna kontynuowac
void blad_krytyczny(const char *opis);

//mozna kontynuowac, ale cos poszlo nie tak
void blad_ostrzezenie(const char *opis);

//niepoprawne dane wejsciowe
void blad_danych(const char *opis);

#endif // BLEDY_H