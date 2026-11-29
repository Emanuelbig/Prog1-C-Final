/*
 * cadena_que_crece.c
 * Ejemplo completo del PDF (partes 1, 2 y 3): leer letras hasta Enter en una
 * cadena que arranca con capacidad 10 y se DUPLICA con realloc cuando se llena.
 *
 * Diferencias con tu clase 3/clase3.c (que tenia un bug):
 *  - alla la linea  cadena[longitud - 1] = caracter;  quedo AFUERA del while,
 *    entonces solo se guardaba el ultimo caracter (el Enter). Va ADENTRO.
 *  - uso una variable temporal para el realloc (la precaucion que marca el PDF).
 *  - caracter es int (getchar devuelve int, asi se puede comparar con EOF).
 */

#include <stdio.h>
#include <stdlib.h>

int main()
{
    char *cadena = NULL;   /* arranca apuntando a nada */
    char *temp;
    int caracter;
    int longitud = 0;      /* cuantas letras tengo guardadas */
    int capacidad = 10;    /* cuantas entran en el bloque actual */

    /* PARTE 1: reserva inicial */
    cadena = (char *)malloc(capacidad * sizeof(char));
    if (cadena == NULL)
    {
        printf("Error: no se pudo asignar memoria dinamica.\n");
        return 1;
    }

    printf("Ingresa caracteres (Enter para terminar):\n");

    /* PARTE 2: leo letra por letra y agrando cuando hace falta */
    while ((caracter = getchar()) != '\n' && caracter != EOF)
    {
        longitud++;

        /* uso >= porque necesito 1 lugar extra para el '\0' del final */
        if (longitud >= capacidad)
        {
            capacidad *= 2;
            temp = (char *)realloc(cadena, capacidad * sizeof(char));
            if (temp == NULL)
            {
                printf("Error: no se pudo asignar mas memoria.\n");
                free(cadena);   /* libero lo que ya tenia antes de irme */
                return 1;
            }
            cadena = temp;      /* realloc puede haber movido el bloque */
            printf("  (se agrando a %d lugares)\n", capacidad);
        }

        cadena[longitud - 1] = (char)caracter;   /* guardo la letra: ADENTRO del while */
    }

    /* PARTE 3: cierro la cadena, la muestro y libero */
    cadena[longitud] = '\0';   /* sin esto printf no sabe donde termina */
    printf("La cadena ingresada es: %s\n", cadena);
    printf("Largo: %d | Capacidad final: %d\n", longitud, capacidad);

    free(cadena);
    cadena = NULL;

    return 0;
}
