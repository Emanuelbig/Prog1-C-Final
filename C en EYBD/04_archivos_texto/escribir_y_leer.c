/*
 * escribir_y_leer.c
 * Los 3 ejemplos del PDF "Archivos de texto y binarios" en un solo programa
 * + un reporte con fprintf en modo "a" (agregar).
 *
 *  1) Escribir caracter por caracter con putc hasta que apriete Enter   ("w")
 *  2) Leer caracter por caracter con getc hasta EOF                    ("r")
 *  3) Agregar renglones con formato usando fprintf                     ("a")
 *  4) Leer renglon por renglon con fgets                               ("r")
 */

#include <stdio.h>
#include <stdlib.h>

int main()
{
    FILE *archivo;
    int ch;                          /* int porque getc/getchar devuelven int (EOF = -1) */
    char renglon[81];
    char *nombre = "texto99.txt";    /* ruta RELATIVA: se crea donde ejecutes el programa */

    /* ---------- 1) ESCRIBIR con putc ---------- */
    if ((archivo = fopen(nombre, "w")) == NULL)   /* "w": lo crea o lo BORRA si ya existia */
    {
        printf("*** El archivo %s no pudo abrirse ***\n", nombre);
        return 1;
    }
    printf("Ingrese caracteres hasta [Enter]: ");
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
        putc(ch, archivo);   /* guarda UN caracter en el archivo */
    }
    putc('\n', archivo);
    fclose(archivo);

    /* ---------- 2) LEER con getc ---------- */
    if ((archivo = fopen(nombre, "r")) == NULL)
    {
        printf("*** El archivo %s no pudo abrirse ***\n", nombre);
        return 1;
    }
    printf("\nContenido de %s caracter a caracter:\n", nombre);
    while ((ch = getc(archivo)) != EOF)   /* EOF = End Of File, definido en stdio.h */
    {
        printf("%c", ch);
    }
    fclose(archivo);

    /* ---------- 3) AGREGAR con fprintf ---------- */
    if ((archivo = fopen(nombre, "a")) == NULL)   /* "a": escribe al final sin borrar */
    {
        printf("*** El archivo %s no pudo abrirse ***\n", nombre);
        return 1;
    }
    fprintf(archivo, "--- REPORTE ---\n");                /* fprintf: el ARCHIVO va primero */
    fprintf(archivo, "Ventas: %d | Recaudacion: $%.2f\n", 45, 15400.50);
    fclose(archivo);

    /* ---------- 4) LEER con fgets ---------- */
    if ((archivo = fopen(nombre, "r")) == NULL)
    {
        printf("*** El archivo %s no pudo abrirse ***\n", nombre);
        return 1;
    }
    printf("\nContenido de %s renglon por renglon:\n", nombre);
    while (fgets(renglon, sizeof(renglon), archivo))   /* NULL cuando no hay mas */
    {
        printf("%s", renglon);   /* el renglon ya trae su \n */
    }
    printf("\n**FIN**\n");
    fclose(archivo);

    return 0;
}
