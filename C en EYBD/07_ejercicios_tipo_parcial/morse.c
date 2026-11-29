/*
 * morse.c
 * "Decodificador de mensajes en codigo Morse" (clase 5 de EyBD, Pecora).
 * Enunciado resumido en enunciados.md.
 *
 * Version terminada de tu clase 5/codigoMorse.c. Lo que se arreglo:
 *  - tabla COMPLETA (A-Z y 0-9), la tuya tenia solo las letras de HELLO WORLD
 *  - for (int i; ...) -> i no estaba inicializado: ahora i = 0
 *  - strcspn(renglon, "\nr\n") -> "\r\n" (Enter de Windows)
 *  - faltaba el punto 2: mostrar el archivo original tal cual
 *  - ruta relativa: morse.txt tiene que estar en la carpeta desde donde ejecutas
 *
 * Puntos clave que pide: leer linea por linea, struct para la tabla,
 * strcmp, strncat, control de error al abrir, modularizar (mostrar/error/pausa).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char ascii;
    char morse[7];   /* el mas largo tiene 5 simbolos + '\0' */
} Traduccion;

/* tabla de traduccion: global, como en tu version */
Traduccion tablamorse[] = {
    {'A', ".-"}, {'B', "-..."}, {'C', "-.-."}, {'D', "-.."}, {'E', "."},
    {'F', "..-."}, {'G', "--."}, {'H', "...."}, {'I', ".."}, {'J', ".---"},
    {'K', "-.-"}, {'L', ".-.."}, {'M', "--"}, {'N', "-."}, {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."}, {'S', "..."}, {'T', "-"},
    {'U', "..-"}, {'V', "...-"}, {'W', ".--"}, {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."},
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."}};

/* cuantos elementos tiene la tabla: bytes totales / bytes de uno */
int total_simbolos = sizeof(tablamorse) / sizeof(tablamorse[0]);

char convierte_morse(char *codigo_buscado);
void error(char *mensaje);
void mostrar(char *titulo, char *contenido);
void pausa(void);
void quitar_espacios_finales(char *s);

int main()
{
    FILE *archivo;
    char ruta[100] = "morse.txt";   /* "ubicado en una ruta especifica (modificable por el usuario)" */
    char renglon[20];
    char mensaje_final[500] = "";   /* aca se van pegando las letras */
    char letra_como_cadena[2];
    int ch;

    printf("Ruta del archivo [Enter = morse.txt]: ");
    fgets(renglon, sizeof(renglon), stdin);
    renglon[strcspn(renglon, "\r\n")] = '\0';
    if (strlen(renglon) > 0)
        strcpy(ruta, renglon);

    archivo = fopen(ruta, "r");
    if (archivo == NULL)
    {
        error("No se pudo abrir el archivo de codigos morse");
        return 1;
    }

    /* PUNTO 2: mostrar el contenido original, caracter por caracter */
    printf("\n == CONTENIDO ORIGINAL ==\n");
    while ((ch = getc(archivo)) != EOF)
        putchar(ch);

    /* PUNTO 3 y 4: vuelvo al principio y decodifico linea por linea */
    rewind(archivo);
    while (fgets(renglon, sizeof(renglon), archivo) != NULL)
    {
        renglon[strcspn(renglon, "\r\n")] = '\0';   /* saco el Enter (Windows o Linux) */
        quitar_espacios_finales(renglon);           /* el enunciado trae "....  " con espacios */

        if (strlen(renglon) == 0)
        {
            strncat(mensaje_final, " ", 1);          /* linea vacia = espacio entre palabras */
        }
        else
        {
            letra_como_cadena[0] = convierte_morse(renglon);
            letra_como_cadena[1] = '\0';            /* char suelto -> cadena para poder usar strncat */
            strncat(mensaje_final, letra_como_cadena, 1);
        }
    }

    fclose(archivo);   /* PUNTO 6 */

    mostrar("MENSAJE DECODIFICADO", mensaje_final);   /* PUNTO 5 */
    pausa();
    return 0;
}

/* recorro la tabla y devuelvo la letra; '?' si el codigo no existe */
char convierte_morse(char *codigo_buscado)
{
    int i;
    for (i = 0; i < total_simbolos; i++)
    {
        if (strcmp(tablamorse[i].morse, codigo_buscado) == 0)   /* 0 = iguales */
            return tablamorse[i].ascii;
    }
    return '?';
}

void quitar_espacios_finales(char *s)
{
    int n = (int)strlen(s);
    while (n > 0 && s[n - 1] == ' ')
        s[--n] = '\0';
}

void error(char *mensaje)
{
    printf("ERROR: %s\n", mensaje);
}

void mostrar(char *titulo, char *contenido)
{
    printf("\n == %s ==\n", titulo);
    printf("%s\n", contenido);
}

void pausa(void)
{
    printf("\nPresione Enter para continuar...");
    getchar();
}
