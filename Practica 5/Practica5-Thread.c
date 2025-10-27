#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <math.h>

#define THREAD_NUM 4

/* Recocha colores*/

#define RED     "\033[1;31m"  // Rojo 
#define GREEN   "\033[1;32m"  // Verde 
#define BLUE    "\033[1;34m"  // Azul 
#define MAGENTA "\033[1;35m"  // Magenta 
#define CYAN    "\033[1;36m"  // Cian
#define YELLOW  "\033[1;33m"  // Amarillo 
#define WHITE   "\033[1;37m"  // Blanco brillante 
#define RESET   "\033[0m"     // Restablecer color

void setColor(const char *color) {     
    printf("%s", color);
}

void *funciones(void *args){
    int j;
    char msg = *(int *)args;


    switch (msg) {

        case 0:
            int acc = 0;
            for(j=0; j<500; j++){ /* Maximo 500 */
                acc += j;
                setColor(RED);
                printf("Hilo 1 [Acumulador] = %d\n", acc);
                usleep(2000000);
            }
            break;

        case 1:
            long long int productoria = 1;
            for(j=1; j<=20; j++){ /* Maximo 20 */
                productoria *= j;
                setColor(GREEN);
                printf("Hilo 2 [Productoria] { n(%d) = %lld}\n", j, productoria); 
                usleep(2000000);
            }
            break;

        case 2:
            long long int potencia = 1;
            for(j=1; j<=62; j++){ /* Maximo 62*/
                potencia = pow(2, j);
                setColor(BLUE);
                printf("Hilo 3 [Potencia 2n] { n(%d) = %lld}\n", j, potencia); 
                usleep(2000000);
            }
            break;

        case 3:
            long long int a = 0;
            int b = 1, temp;                 
            for (j = 0; j < 46; j++) {   /* Maximo 46 */
                setColor(YELLOW);
                printf("Hilo 4 [Fibonacci] { n(%d) = %lld}\n", j, a);                   
                temp = a + b;                     
                a = b;                     
                b = temp;                     
                usleep(2000000);                 
            }
            break;

    }


}


int main(){

    int i;

    pthread_t thread[THREAD_NUM];

    printf("Process id padre = %d\n", getpid());
    

    for(i=0; i<THREAD_NUM; i++){
        if(pthread_create(&thread[i], NULL, funciones, &i) != 0){
            printf("Ha ocurrido un error con el hilo");
        }
    }

    for(i=0; i<THREAD_NUM; i++){
        pthread_join(thread[i], NULL);
    }

    
    return 0;
}

