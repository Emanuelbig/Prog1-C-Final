/*
 * recursivos_cadenas_arreglos.c
 * Recursividad aplicada a cadenas y arreglos (lo que mas cae en parcial).
 *
 *  - invertir_cadena: invierte la cadena EN EL LUGAR, intercambiando puntas
 *    (practica, ejercicio 4 -> tu clase 2/ejercicios/ejercicio4.c)
 *  - recu: IMPRIME al reves usando la pila (Ejercicio 04 bis del PDF)
 *  - sumar_arreglo: suma un int[] sin for
 *  - contar_clasicos / suma_precios: lo mismo pero con arreglos de struct
 *    (tus bibliotecaEjRepaso.c y ejercicioKioscoInventado.c)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int id;
    char titulo[40];
    int anio;
    float precio;
} Libro;

void invertir_cadena(char *cad, int inicio, int fin);
void recu(char x[], int y);
int sumar_arreglo(int v[], int n);
int contar_clasicos(Libro *libros, int cantidad);
float suma_precios(Libro *libros, int cantidad);

int main()
{
    char palabra[50] = "recursividad";
    int numeros[] = {10, 20, 5, 15};
    Libro libros[] = {
        {1, "Rayuela", 1963, 15000},
        {2, "Harry Potter", 1997, 22000},
        {3, "El codigo Da Vinci", 2003, 18000},
        {4, "Ficciones", 1944, 12500}};
    int cant_libros = sizeof(libros) / sizeof(libros[0]);   /* 4: total de bytes / bytes de 1 */

    printf("Imprimir al reves (sin tocar la cadena): ");
    recu(palabra, 1);   /* arranca en 1 porque imprime x[y-1] */
    printf("\n");

    invertir_cadena(palabra, 0, (int)strlen(palabra) - 1);
    printf("Cadena invertida en el lugar: %s\n", palabra);

    printf("Suma del arreglo {10,20,5,15} = %d\n", sumar_arreglo(numeros, 4));   /* 50 */
    printf("Libros clasicos (antes del 2000) = %d\n", contar_clasicos(libros, cant_libros)); /* 3 */
    printf("Suma de precios = %.2f\n", suma_precios(libros, cant_libros));          /* 67500 */

    return 0;
}

/* Cambio la primera con la ultima, y me llamo con el "medio" que queda.
   Caso base: cuando las puntas se cruzan (inicio >= fin) ya esta todo dado vuelta. */
void invertir_cadena(char *cad, int inicio, int fin)
{
    char temporal;

    if (inicio >= fin)
        return;

    temporal = cad[inicio];   /* swap clasico con variable auxiliar */
    cad[inicio] = cad[fin];
    cad[fin] = temporal;

    invertir_cadena(cad, inicio + 1, fin - 1);
}

/* Bajo hasta el '\0' y RECIEN AL VOLVER imprimo -> sale al reves.
   Ojo: con una cadena vacia lee x[1], que esta fuera de la cadena. */
void recu(char x[], int y)
{
    if (x[y])
        recu(x, y + 1);
    printf("%c", x[y - 1]);
}

/* el ultimo + la suma de los anteriores.  caso base: n == 0 -> 0 */
int sumar_arreglo(int v[], int n)
{
    if (n == 0)
        return 0;
    return v[n - 1] + sumar_arreglo(v, n - 1);
}

/* si el ultimo es clasico sumo 1, si no sumo 0, y sigo con el resto */
int contar_clasicos(Libro *libros, int cantidad)
{
    if (cantidad == 0)
        return 0;

    if (libros[cantidad - 1].anio < 2000)
        return 1 + contar_clasicos(libros, cantidad - 1);
    else
        return 0 + contar_clasicos(libros, cantidad - 1);
}

float suma_precios(Libro *libros, int cantidad)
{
    if (cantidad == 0)
        return 0;
    return libros[cantidad - 1].precio + suma_precios(libros, cantidad - 1);
}
