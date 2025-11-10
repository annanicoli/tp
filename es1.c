#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int main() {
    pid_t pid;
    int status;

    printf("PID del processo principale: %d\n\n", getpid());

    pid = fork();

    if (pid < 0) {
        perror("Errore");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) {
        printf(" Processo FIGLIO Avviato\n");
        printf("Sono il figlio. PID: %d, PID padre: %d\n", getpid(), getppid());
        
        printf("Figlio:");
        sleep(2); 

        int risultato_calcolo = 10 * 5;
        printf("Figlio: Calcolo completato. Risultato: %d\n", risultato_calcolo);
        
        printf("Figlio: Terminato.\n\n");
        
        exit(42); 
    }else {
        printf(" Processo PADRE Avviato\n");
        printf("Sono il padre. PID: %d, PID figlio creato: %d\n", getpid(), pid);
        printf("Padre: In attesa della terminazione del figlio...\n");
        wait(&status);

        printf("\nPadre: Rilevata terminazione del figlio.\n");
        if (WIFEXITED(status)) {
            printf("Padre: Il figlio e' terminato normalmente.\n");
            printf("Padre: Codice di uscita del figlio: %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Padre: Il figlio e' terminato a causa di un segnale.\n");
            printf("Padre: Segnale che ha causato la terminazione: %d\n", WTERMSIG(status));
        } else {
            printf("Padre: Il figlio e' terminato in modo anomalo.\n");
        }
        
        printf("Padre: Terminato.\n");
    }

    return 0;
}
