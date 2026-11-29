/*
 * copiar_archivo.c
 * Ejercicio 1 de clase 4: "Capturar un texto de varios renglones desde un
 * archivo de origen y guardarlo en su totalidad en un archivo de destino."
 *
 * Paso A: se crea origen.txt con lo que escribas (terminas con /exit).
 * Paso B: se copia renglon por renglon a destino.txt.
 *
 * Analogia: el libro (origen) y el cuaderno (destino). Leo un renglon del
 * libro y lo escribo en el cuaderno, hasta que se termina el libro.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    FILE *origen;
    FILE *destino;
    char renglon[256];   /* buffer: guarda un renglon por vez */
    int copiados = 0;

    /* ---------- Paso A: crear el origen desde el teclado ---------- */
    origen = fopen("origen.txt", "w");
    if (origen == NULL)
    {
        puts("Error: no se pudo crear origen.txt");
        return 1;
    }

    puts("Escribi los renglones que quieras. Para terminar escribi /exit y Enter:");
    while (fgets(renglon, sizeof(renglon), stdin) != NULL)
    {
        if (strcmp(renglon, "/exit\n") == 0)   /* strcmp devuelve 0 si son IGUALES */
            break;
        fputs(renglon, origen);
    }
    fclose(origen);

    /* ---------- Paso B: copiar ---------- */
    origen = fopen("origen.txt", "r");
    destino = fopen("destino.txt", "w");

    if (origen == NULL || destino == NULL)
    {
        puts("Error: no se pudo abrir algun archivo para copiar");
        if (origen != NULL) fclose(origen);     /* cierro el que si se abrio */
        if (destino != NULL) fclose(destino);
        return 1;
    }

    while (fgets(renglon, sizeof(renglon), origen) != NULL)   /* leo del libro... */
    {
        fputs(renglon, destino);                               /* ...escribo en el cuaderno */
        copiados++;
    }

    fclose(origen);
    fclose(destino);

    printf("Se copiaron %d renglones a destino.txt\n", copiados);
    return 0;
}
