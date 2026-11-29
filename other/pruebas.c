#include "../tp final programacion 1/utiles.h"
/*


int main()
{
    int minimo, maximo, numero;

    srand(time(NULL)); // una sola vez, al principio del programa

    printf("Ingrese el valor minimo: ");
    scanf("%d", &minimo);

    printf("Ingrese el valor maximo: ");
    scanf("%d", &maximo);

    // Si los cargaron al reves, los intercambiamos
    if (minimo > maximo)
    {
        printf("El minimo era mayor que el maximo, se intercambian.\n");
        swap(&minimo, &maximo);
    }

    numero = generarNumAleatorio(minimo, maximo);

    printf("Numero aleatorio entre %d y %d: %d\n", minimo, maximo, numero);

    return 0;
}
*/

int main()
{
    int edad;
    char letra;
    char nombre[50];
    int c;

    printf("Edad: ");
    scanf("%d", &edad);
    while (getchar() != '\n' && c != EOF)
        ;

    printf("Letra: ");
    scanf("%c", &letra);
    while (getchar() != '\n' && c != EOF)
        ;

    printf("Nombre: ");
    fgets(nombre, sizeof(nombre), stdin);
    // aca no hace falta limpiar el buffer por que fgets se como el enter ('\n')

    printf("tu edad es %d y tu letra es %c\n", edad, letra);

    return 0;
}