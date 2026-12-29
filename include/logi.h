//zapis przebiegfu symulacji do pliku i na ekran
#ifndef LOGI_H
#define LOGI_H

//kto - nazwa procesu w logu
//wyczysc = 1 kasuje stara zawartosc
void otworz_logi(const char *kto, int wyczysc);
//SZCZEGOLY zawsze do pliku a na ekran tylko w wolnym trybie
void loguj(const char *format, ...);
//WAZNE zawsze do pliku i na ekran
void loguj_wazne(const char *format, ...);

void zamknij_logi(void);

#endif