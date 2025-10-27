#include <stdio.h>
#include <math.h>

float stack[9];

void printstack(void){

    printf("\n******Calculadora RPN******\n");
    int i;
    for(i=1;i<9;i++)
    {
        printf("%d", 9 - i);
        printf(". ");
        printf("%f", stack[i]);
        printf("\n");
    }

}

void pushstack(float *stack, double value){
    int i;

    for (i = 1; i < 9; i++) {
        stack[i] = stack[i+1];  
    }

    stack[8] = value;
}

double popstack(float *stack){
    int i;
    double tmp = stack[8];

    for (i = 8; i > 0; i--) {
        stack[i] = stack[i-1];
    }

    return tmp;
}

void cleanstack(float *stack){
    int i;

    for (i = 0; i < 9; i++) {
        stack[i] = 0.0;
    }
}

void makeoperation(float *stack, char op){
    if(op == '+' || op == '-' || op == '/' || op == '*' || op == 'p'){
        double a = popstack(stack);
        double b = popstack(stack);
        switch(op){
            case '+': pushstack(stack, (a+b)); break;
            case '-': pushstack(stack, (b-a)); break;
            case '/': 
                    if(a==0.0){
                        printf("No se puede dividir por cero \n");
                        pushstack(stack, b);
                        pushstack(stack, a);
                        break;
                    }else{
                        pushstack(stack, (b/a)); break;
                    };
                    break;
            case '*': pushstack(stack, (a*b)); break;
            case 'p': pushstack(stack, pow(b,a)); break;
        }
    }

    if(op == 'r' || op == 's' || op == 'c' || op == 't' ){
        double a = popstack(stack);
        switch(op){
            case 'r': 
                    if(a<0){
                        printf("No se puede raiz de un numero negativo \n");
                        pushstack(stack, a);
                    }else{
                        pushstack(stack, sqrt(a));
                    };
                    break;
            case 's': pushstack(stack, sin(a * M_PI / 180.0)); break;
            case 'c': pushstack(stack, cos(a * M_PI / 180.0)); break;
            case 't': 
                    if(a==90 || a == 270){
                        printf("No esta definido en la funcion tangente \n");
                        pushstack(stack, a);
                    }else{
                        pushstack(stack, tan(a * M_PI / 180.0)); break;
                    };
                    break;
        }
    }

}



int main(){
    
    while(1){
        int choice;

        printstack();

        printf("\n Que desea hacer? \n");
        printf("1. Ingresar un numero\n2. Seleccionar operacion\n3. Limpiar ultima entrada\n4. Limpiar todo\n5. Salir");
        
        printf("\n Que desea hacer? \n");
        scanf("%d", &choice);

        switch(choice){
            case 1:
                double num;
                printf("Ingrese un numero: ");
                if(scanf("%lf", &num) !=1){
                    printf("La entrada no es flotante");
                }else{
                    pushstack(stack, num);
                };
                break;
            case 2:
                char op;
                printf("Ingrese una operacion (+, -, *, /, p(potencia), s(sen), c(cos), t(tan), r(raiz cuadrada)): ");
                if(scanf(" %c", &op) !=1){
                    printf("La entrada no es un caracter valido");    
                }else{
                    makeoperation(stack, op);
                };
                break;
            case 3:
                popstack(stack);
                break;
            case 4:
                cleanstack(stack);
                break;
            case 5:
                return 0;
            default:
                printf("Opcion invalida. Intente de nuevo");
        }
    }
    return 0;
}


