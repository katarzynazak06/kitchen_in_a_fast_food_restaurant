# Notatki do raportu

## Założenia własne
- Ser cheddar dostarcza źródło 3 (treść zadania nie podaje jego źródła).
- Minimalna pojemność magazynu to 17: po jednej sztuce każdego składnika.
- Program `obsluga` jest dodany: losuje zamówienia i odbiera dania.
- Polecenie_2 zamyka magazyn, więc kończą wszyscy, którzy z niego korzystają.
- Liczba procesów jest stała, a zamówienia to komunikaty, nie procesy.
- Każdy składnik ma stały limit miejsc w magazynie, a limity sumują się do P. 
Zapobiega to zakleszczeniu po zapełnieniu magazynu jednym składnikiem.

## Napotkane problemy
- Czas odbioru dań był skalowany razem z czasem kuchni, więc nie dało się
  mieć szybkiej kuchni i wolnego odbioru. Rozdzielono oba parametry.

## Wyniki sprawdzeń
### Logi
Cztery procesy jednocześnie zapisywały po 10 000 linii do wspólnego pliku
`symulacja.log`. Zapis chroni semafor `SEM_LOGI`.

Polecenie: `time KUCHNIA_CZAS=0 ./kierownik 100 5 5 5`

| Co sprawdzono | Oczekiwano | Otrzymano |
|---|---|---|
| linie testowe w pliku | 40000 | 40000 |
| wszystkie linie (z „Start” i „Koniec pracy”) | 40002 | 40002 |
| linie pomieszane | 0 | 0 |
| czas | - | 1,2 s |

Wniosek: żadna linia nie zginęła i żadna nie pomieszała się z inną.

Kod sprawdzenia (nie jest częścią programu):
```c
for (int i = 0; i < 4; i++) {
    if (fork() == 0) {
        for (int j = 0; j < 10000; j++) {
            loguj("TEST proces %d, linia %d", i, j);
        }
        _exit(0);
    }
}
while (wait(NULL) > 0) {
}
```

### Uruchamianie wielu procesów
Polecenie: `time KUCHNIA_CZAS=0 ./kierownik 100 5 5 5 100 100`
Wynik: 701 procesów potomnych zakończonych bez błędu w 0,36 s.

### Nieudany fork()
Limit procesów obniżono przez `ulimit -u`, a wstępne sprawdzanie limitu
tymczasowo wyłączono, żeby `fork()` zawiódł w trakcie uruchamiania.
Wynik: `fork: Resource temporarily unavailable`. Wszystkie 11 uruchomionych
procesów zostało zamkniętych, a `ipcs` nie pokazał żadnych zasobów.

### Dostawy przy dużym tłoku
Polecenie: `KUCHNIA_CZAS=0 ./kierownik 10000 5 5 5 50 1` (200 dostawców)

| Co sprawdzono | Oczekiwano | Otrzymano |
|---|---|---|
| liczba dostaw | 5884 | 5884 |
| największa zajętość magazynu | 10000 | 10000 |

Wniosek: dostawcy zapełnili magazyn całkowicie i ani razu go nie przepełnili.

### Brak busy waiting
Przy pełnym magazynie `ps` pokazał dla wszystkich dostawców stan `S` (śpi)
i czas procesora 00:00:00.

### Limit procesów
Polecenie: `./kierownik 100 5 5 5 1000 1000`
Wynik: działa 131, potrzeba 7005 nowych, limit 5010 - program odmówił startu.

### Sekcja krytyczna
Dwa procesy zwiększały ten sam licznik w pamięci dzielonej po 1 000 000 razy.

| Wariant | Oczekiwano | Otrzymano |
|---|---|---|
| bez semafora | 2000000 | 1069443 |
| z semaforem | 2000000 | 2000000 |

Wniosek: bez semafora dochodzi do wyścigu i część zmian ginie.

Kod sprawdzenia (nie jest częścią programu):
```c
for (int j = 0; j < 1000000; j++) {
    zablokuj(SEM_MAGAZYN);
    pamiec->zajete++;
    odblokuj(SEM_MAGAZYN);
}
```

### Pobieranie składników bez zakleszczenia
Pracownik rezerwuje wszystkie składniki dania jedną operacją `semop`.

| Polecenie (KUCHNIA_CZAS=0) | Zamówienia | Gotowe | Bilans | Zajętość |
|---|---|---|---|---|
| `./kierownik 100 5 5 5 5 5 2000` | 2000 | 2000 | poprawny | 1-100 z 100 |
| `./kierownik 17 5 5 5 3 5 500` | 500 | 500 | poprawny | końcowa 17 z 17 |

Wniosek: nawet przy jednej sztuce każdego składnika i 15 pracownikach
nie doszło do zakleszczenia ani zgubienia składników.