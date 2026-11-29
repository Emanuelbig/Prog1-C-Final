/*
 * vocales_consonantes.c
 * Ejercicio 06 de "Manejo de cadenas y recursividad".
 *
 * Contar vocales y consonantes de una frase. La funcion recibe la cadena y
 * DOS punteros a int, y "devuelve" los dos resultados por parametro.
 * (Este era el que te quedo a medias en clase 2/recursividad-ejemplos-6.c)
 *
 * Esta la version ITERATIVA (con while) y la RECURSIVA (con posicion).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>   /* tolower */

void contar_iterativo(char x[], int *vocales, int *consonantes);
void contar_recursivo(char x[], int *vocales, int *consonantes, int posicion);
int es_vocal(char c);

int main()
{
    char cad[81];
    int voc, cons;

    printf("Ingrese una frase: ");
    scanf(" %80[^\n]", cad);

    /* ---- iterativa: la funcion misma pone los contadores en 0 ---- */
    contar_iterativo(cad, &voc, &cons);   /* & = le paso la DIRECCION para que la funcion escriba ahi */
    printf("\n[Iterativa] Vocales: %d | Consonantes: %d\n", voc, cons);

    /* ---- recursiva: los contadores se inicializan ACA, afuera ---- */
    voc = 0;
    cons = 0;
    contar_recursivo(cad, &voc, &cons, 0);   /* arranca en la posicion 0 */
    printf("[Recursiva] Vocales: %d | Consonantes: %d\n", voc, cons);

    return 0;
}

int es_vocal(char c)
{
    c = tolower(c);   /* paso a minuscula y comparo 5 casos en vez de 10 */
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}

void contar_iterativo(char x[], int *vocales, int *consonantes)
{
    int i = 0;
    char c;

    *vocales = 0;        /* *vocales = "el int que esta en esa direccion" */
    *consonantes = 0;

    while (x[i])
    {
        c = x[i];
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))   /* solo letras */
        {
            if (es_vocal(c))
                (*vocales)++;      /* los parentesis son OBLIGATORIOS: *vocales++ mueve el puntero */
            else
                (*consonantes)++;
        }
        i++;
    }
}

/* Version recursiva: "posicion" reemplaza al i del while.
   Caso base: llegar al '\0' (no hago nada y la recursion termina sola).
   Paso recursivo: clasifico x[posicion] y me llamo con posicion + 1. */
void contar_recursivo(char x[], int *vocales, int *consonantes, int posicion)
{
    char c = x[posicion];

    if (c != '\0')
    {
        if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
        {
            if (es_vocal(c))
                (*vocales)++;
            else
                (*consonantes)++;
        }
        contar_recursivo(x, vocales, consonantes, posicion + 1);
        /* aca vocales ya es un puntero, por eso NO lleva & */
    }
}
