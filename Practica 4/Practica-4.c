#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t pid;
    int i, j;
    int acc = 0;

    // Codigo de los hijos

    for (i = 0; i < 3; i++) {
        pid = fork(); 

        if (pid == 0) {
            for(j=0; j<5; j++){
                acc = (acc+1)+j;
                printf("Hijo[%d] con el PID = %d ---- Acumulador = %d\n", i+1, getpid(), acc);
            }
            printf("Hijo[%d] PPID: %d\n", i+1, getppid());

            exit(0); 
        } else if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

    }

    // Codigo del padre
    
    for (i = 0; i < 3; i++) {
        wait(NULL); 
    }

    for(j=0; j<5; j++){
        acc = (acc+1)+j;
        printf("Padre con el PID = %d ---- Acumulador = %d\n", getpid(), acc);
    }

    return 0;
}