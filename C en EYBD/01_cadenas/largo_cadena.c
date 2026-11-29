/*
 * largo_cadena.c
 * Ejercicio 01 y 02 de "Manejo de cadenas y recursividad" (Pecora).
 *
 * 01: Ingresar una cadena, mostrarla y calcular su largo con una funcion
 *     propia LargoCad (sin usar strlen).
 * 02: Lo mismo pero la cadena se crea con memoria dinamica (malloc).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* prototipo: siempre arriba del main */
int largo_cad(char *cad);

int main()
{
    char cad[81];   /* 80 letras utiles + 1 lugar para el '\0' */
    char *din;      /* para la version con memoria dinamica */
    int i;

    /* ---------- EJERCICIO 01: arreglo estatico + fgets ---------- */
    printf("Ingrese una frase: ");
    fgets(cad, sizeof(cad), stdin);      /* sizeof(cad) = 81 porque cad es un ARREGLO */
    cad[strcspn(cad, "\n")] = '\0';      /* saco el Enter que guarda fgets */

    printf("[%30s]\n", cad);             /* 30 lugares, alineado a la derecha */
    printf("[%-30s]\n", cad);            /* 30 lugares, alineado a la izquierda */
    printf("Largo con mi funcion: %d\n", largo_cad(cad));
    printf("Largo con strlen    : %d\n", (int)strlen(cad));

    /* recorrido caracter por caracter */
    for (i = 0; cad[i] != '\0'; i++)
    {
        printf("-%c-", cad[i]);
    }
    printf("\n\n");

    /* ---------- EJERCICIO 02: memoria dinamica + scanf %[^\n] ---------- */
    din = (char *)malloc(81 * sizeof(char));   /* pido 81 bytes en el heap */
    if (din == NULL)                           /* SIEMPRE validar */
    {
        printf("No hay memoria disponible\n");
        exit(1);
    }

    printf("Ingrese otra frase: ");
    scanf(" %80[^\n]", din);   /* el espacio saltea Enters viejos; 80 = tope de letras */
    /* OJO: aca NO sirve sizeof(din): daria 4 u 8 (lo que pesa un puntero) */

    printf("%30s\n", din);
    printf("Largo: %d\n", largo_cad(din));

    free(din);     /* devuelvo la memoria que pedi prestada */
    din = NULL;    /* buena practica: el puntero ya no apunta a nada valido */

    return 0;
}

/* Cuenta letras hasta encontrar el '\0'.
   cad[i] vale 0 (falso) cuando llega al '\0', por eso el for corta solo. */
int largo_cad(char *cad)
{
    int i;
    for (i = 0; cad[i]; i++)
    {
        /* no hace falta nada adentro: solo avanzo i */
    }
    return i;
}
