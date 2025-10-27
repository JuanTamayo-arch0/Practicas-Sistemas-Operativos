#include <stdio.h>

int main() {

    float ab; /* Area de la base de la piramide*/
    float h; /* Altura de la piramide */
    float vol; /* Resultado del volumen de la piramide */

    printf("Ingrese el area de la base de la piramide \n");
    scanf("%f", &ab);

    printf("Ingrese la altura de la piramide \n");
    scanf("%f", &h);

    vol = (1.0 / 3.0) * ab * h; /* Calculo del volumen */

    printf("El volumen de la piramide es igual a: ");
    printf("%0.3f", vol); /* Imprime el resultado */

}
