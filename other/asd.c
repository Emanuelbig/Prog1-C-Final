#include "utiles.h"

int main(){
    limpiaPantalla();
    utf8();
    srand(time(NULL)); 
    int num1 =5, num2=19;
    char texto1[50]; 
    char texto2[50];
    linea( 20, 'a');
   
    linea( 20, 'b');

    printf("ingrese un texto");
    scanf("%49s", texto1);
    limpiarBuffer();
    printf("ingrese un texto");
    scanf("%49s",texto2);
    limpiarBuffer();

    if (sonIguales(texto1, texto2))
    {
        printf("Si, son iguales");
    } else
    {
        printf("No son iguales");
    }
    
    //generarNumAleatorio(num1, num2);

    printf("num aleatorio entre %d y %d = %d",num1,num2,generarNumAleatorio(num1, num2));
    return 0;
}