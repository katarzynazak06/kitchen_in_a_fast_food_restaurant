/* Kierownik 
proces glowny symulacji kuchni
docelowo: tworzy zasoby ipc, uruchamia pozostale procesy,
przyjmuje polecenia 1-4 i sprzata po zakonczeniu pracy 
*/
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>

int main(void) {
    pid_t moj_pid = getpid();
    pid_t pid_rodzica = getppid();

    printf("[KIEROWNIK] Start. PID=%d, PPID=%d\n", (int)moj_pid, (int)pid_rodzica);
    printf("[KIEROWNIK] Koniec pracy.\n");
    return EXIT_SUCCESS;
}