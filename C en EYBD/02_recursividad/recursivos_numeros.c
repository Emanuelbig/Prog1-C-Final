/*
 * recursivos_numeros.c
 * Practica de recursividad (Pecora), ejercicios 1, 2, 3, 5 y 6
 * + Ejercicio 05 del PDF (suma recursiva con puntero).
 *
 * El main no pide nada por teclado: muestra cada funcion con valores fijos
 * para que veas rapido que da cada una. Cambia los numeros y proba.
 */

#include <stdio.h>
#include <stdlib.h>

int factorial(int n);
int fibonacci(int n);
int suma_naturales(int n);
int potencia(int base, int exponente);
int contar_digitos(int n);
void suma(int a, int b, int *s);

int main()
{
    int i, k;

    printf("factorial(5)        = %d\n", factorial(5));          /* 120 */
    printf("suma_naturales(4)   = %d\n", suma_naturales(4));     /* 4+3+2+1+0 = 10 */
    printf("potencia(2, 10)     = %d\n", potencia(2, 10));       /* 1024 */
    printf("contar_digitos(-4521) = %d\n", contar_digitos(-4521)); /* 4 */
    printf("contar_digitos(0)   = %d\n", contar_digitos(0));     /* 1 */

    suma(3, 2, &k);   /* el resultado vuelve por puntero, no con return */
    printf("suma(3, 2, &k)  ->  k = %d\n", k);                   /* 5 */

    printf("Primeros 10 de Fibonacci: ");
    for (i = 0; i < 10; i++)
    {
        printf("%d ", fibonacci(i));                             /* 0 1 1 2 3 5 8 13 21 34 */
    }
    printf("\n");

    return 0;
}

/* n! = n * (n-1)!     caso base: 0! = 1! = 1 */
int factorial(int n)
{
    if (n <= 1)
        return 1;
    return n * factorial(n - 1);
}

/* fib(n) = fib(n-1) + fib(n-2)     casos base: fib(0)=0, fib(1)=1
   Recursion DOBLE: correcta pero lenta para n grandes. */
int fibonacci(int n)
{
    if (n == 0)
        return 0;
    if (n == 1)
        return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

/* n + (n-1) + ... + 0     caso base: 0 */
int suma_naturales(int n)
{
    if (n == 0)
        return 0;
    return n + suma_naturales(n - 1);
}

/* base^exp = base * base^(exp-1)     caso base: base^0 = 1 */
int potencia(int base, int exponente)
{
    if (exponente == 0)
        return 1;
    return base * potencia(base, exponente - 1);
}

/* cada vez que divido por 10 le saco un digito.
   caso base: si ya es de un digito (< 10) devuelvo 1 */
int contar_digitos(int n)
{
    if (n < 0)
        n = -n;          /* saco el signo */
    if (n < 10)
        return 1;
    return 1 + contar_digitos(n / 10);
}

/* a + b = (a + (b-1)) + 1     caso base: b == 0 -> el resultado es a
   El +1 se hace AL VOLVER de la llamada (seguimiento en teoria.md). */
void suma(int a, int b, int *s)
{
    if (b == 0)
        *s = a;
    else
    {
        suma(a, b - 1, s);
        *s = *s + 1;
    }
}
