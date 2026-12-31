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