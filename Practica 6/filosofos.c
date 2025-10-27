/* LIBRERIAS NECESARIAS */

#include <pthread.h>
#include <semaphore.h>
#include <stdio.h>
#include <unistd.h>

/* DEFINIR CONSTANTES */

#define N 5
#define PENSANDO 2
#define HAMBRIENTO 1
#define COMIENDO 0
#define IZ ((phnum + 9) % N)

/* INICIALIZAR LAS VARIABLES */

int state[N];
int phil[N];
sem_t mutex;
sem_t S[N];

/* FUNCION TEST: No devuelve ningun valor. 
Prueba si los tenedores estan disponibles y dado el caso 
los toma y come */

void test(int phnum){
    if (state[phnum] == HAMBRIENTO&& state[IZ] != COMIENDO&& state[((phnum + 1) % N)] != COMIENDO) {
        state[phnum] = COMIENDO;
        usleep(2);
        printf("{Filosofo %d} toma el tenedor %d y %d\n",phnum + 1, IZ + 1, phnum + 1);
        printf("{Filosofo %d} esta comiendo\n", phnum + 1);
        sem_post(&S[phnum]);
        usleep(6);
    }
}

/* FUNCION TOMARTENEDOR: No devuelve ningun valor
Cambia el estado del filosofo a hambriento y llama la funcion test */

void tomarTenedor(int phnum){
    sem_wait(&mutex);
    state[phnum] = HAMBRIENTO;
    printf("{Filosofo %d} esta hambriento\n", phnum + 1);
    test(phnum);
    sem_post(&mutex);
    sem_wait(&S[phnum]);
    sleep(1);
}

/* FUNCION DEVOLVERTENEDOR: No devuelve ningun valor
Cambia el estado del filosofo a pensativo y llama la funcion test */


void devolverTenedor(int phnum){
    sem_wait(&mutex);
    state[phnum] = PENSANDO;
    printf("{Filosofo %d} devuelve el tenedor %d y %d a la mesa\n",phnum + 1, IZ + 1, phnum + 1);
    printf("{Filosofo %d} esta pensando\n", phnum + 1);
    test(IZ);
    test(((phnum + 1) % N));
    sem_post(&mutex);
}

/* FUNCION FILOSOFO: No devuelve ningun valor
Loop infinito que controla las acciones de los filosofos */

void* filosofo(void* num){
    while (1) {
        int* i = num;
        sleep(1);
        tomarTenedor(*i);
        sleep(0);
        devolverTenedor(*i);
    }
}


int main(){
    int i;
    pthread_t thread_id[N];
    sem_init(&mutex, 0, 1);
    for (i = 0; i < N; i++) phil[i] = i;
    for (i = 0; i < N; i++) sem_init(&S[i], 0, 0);
    for (i = 0; i < N; i++) {
        pthread_create(&thread_id[i], NULL,filosofo, &phil[i]);
        printf("El filosofo %d esta pensando\n", i + 1);
    }
    
    for (i = 0; i < N; i++)pthread_join(thread_id[i], NULL);
}