/*
 * contar_palabras_vocales.c
 * Ejercicios 2 y 3 de clase 4:
 *   2) Contar la cantidad de palabras por renglon de un archivo de texto.
 *   3) Contar la cantidad de vocales por renglon.
 *
 * Primero crea lorem.txt con 3 renglones (asi no depende de rutas viejas),
 * despues lo lee y cuenta. Es la version terminada de tus
 * contarCantidadDePalabrasDeunRenglon.c y contarLasVocalesDePalabras.c
 *
 * Tecnica de la BANDERA:
 *   dentro_de_palabra = false cuando veo espacio/tab/Enter
 *   si veo otra cosa y la bandera estaba en false -> empieza palabra nueva (+1)
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

bool es_vocal(char c);
bool es_separador(char c);

int main()
{
    FILE *archivo;
    char renglon[256];
    int numero_renglon = 0;
    int palabras_total = 0;
    int vocales_total = 0;
    int i, palabras, vocales;
    bool dentro_de_palabra;

    /* ---- creo el archivo de prueba ---- */
    archivo = fopen("lorem.txt", "w");
    if (archivo == NULL)
    {
        puts("No se pudo crear lorem.txt");
        return 1;
    }
    fputs("Lorem ipsum dolor sit amet, consectetur adipiscing elit.\n", archivo);
    fputs("Sed do eiusmod   tempor incididunt ut labore.\n", archivo);   /* espacios de mas a proposito */
    fputs("Ut enim ad minim veniam\n", archivo);
    fclose(archivo);

    /* ---- lo leo y cuento ---- */
    archivo = fopen("lorem.txt", "r");
    if (archivo == NULL)
    {
        puts("No se pudo abrir lorem.txt");
        return 1;
    }

    while (fgets(renglon, sizeof(renglon), archivo) != NULL)
    {
        palabras = 0;   /* los contadores POR RENGLON se reinician en cada vuelta */
        vocales = 0;
        dentro_de_palabra = false;
        numero_renglon++;

        for (i = 0; renglon[i] != '\0'; i++)
        {
            if (es_separador(renglon[i]))
            {
                dentro_de_palabra = false;
            }
            else if (!dentro_de_palabra)
            {
                dentro_de_palabra = true;
                palabras++;
            }

            if (es_vocal(renglon[i]))
                vocales++;
        }

        printf("Renglon %d: %d palabras, %d vocales\n", numero_renglon, palabras, vocales);
        palabras_total += palabras;
        vocales_total += vocales;
    }

    fclose(archivo);

    printf("\nTotal: %d renglones, %d palabras, %d vocales\n",
           numero_renglon, palabras_total, vocales_total);
    return 0;
}

bool es_separador(char c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\r';
}

bool es_vocal(char c)
{
    c = tolower(c);
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
}
