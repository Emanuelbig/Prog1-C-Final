/*
 * mayusculas_e_inverso.c
 * Ejercicio 03 (Mayu) y 04 (Inverso) de "Manejo de cadenas y recursividad".
 *
 * 03: funcion mayu() que recibe la cadena original y una destino, y deja en
 *     la destino todo en MAYUSCULAS. La conversion letra por letra la hace mayor().
 * 04: funcion inverso() que recibe la cadena y su largo y la muestra al reves
 *     (version iterativa; la recursiva esta en 02_recursividad).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char mayor(char x);
void mayu(char x[], char y[]);
void inverso(char x[], int ultimo);

int main()
{
    char cad01[81];
    char cad02[81];

    printf("Ingrese un nombre: ");
    scanf(" %80[^\n]", cad01);

    mayu(cad01, cad02);   /* cad01 queda igual, el resultado va a cad02 */
    printf("Original  : %s\n", cad01);
    printf("Mayusculas: %s\n", cad02);

    printf("Al reves  : ");
    inverso(cad01, (int)strlen(cad01) - 1);   /* le paso la posicion de la ULTIMA letra */
    printf("\n");

    return 0;
}

/* Si es minuscula le resto 32 (tabla ASCII: 'a'=97, 'A'=65). Si no, la dejo igual.
   Es lo mismo que hace toupper() de ctype.h. */
char mayor(char x)
{
    return (x >= 'a' && x <= 'z') ? x - 32 : x;
}

/* Recorro x y voy copiando en y la version en mayuscula. Al final cierro y con '\0'. */
void mayu(char x[], char y[])
{
    int i = 0;
    while (x[i])
    {
        y[i] = mayor(x[i]);
        i++;
    }
    y[i] = '\0';   /* sin esto y no seria una cadena valida */
}

/* Imprime desde la ultima posicion hasta la 0.
   El profe llama inverso(cad, largo): eso arranca en el '\0' (no se ve, pero imprime
   un caracter nulo). Pasando largo-1 arrancamos justo en la ultima letra. */
void inverso(char x[], int ultimo)
{
    while (ultimo >= 0)
    {
        printf("%c", x[ultimo--]);   /* uso x[ultimo] y DESPUES resto 1 */
    }
}
