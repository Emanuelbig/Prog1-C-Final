/*
 * alta_y_listado.c
 * El ejemplo del PDF "Archivos de texto y binarios" (partes 1 a 3 + lectura
 * + conteo) armado con un menu, como tu clase 4/"Programa con base de datos.c".
 *
 *  1) Cargar personas    -> "ab"  (agrega sin borrar)
 *  2) Listar             -> "rb"  lectura adelantada fread + while(!feof)
 *  3) Contar registros   -> fseek(SEEK_END) + ftell / sizeof
 *  4) Ver la persona N   -> acceso directo: fseek(n * sizeof, SEEK_SET)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARCHIVO "datos.dat"

typedef struct
{
    char nombre[25];
    int edad;
} Registro;

void limpiar_buffer(void);
void cargar(void);
void listar(void);
int contar(void);
void ver_por_numero(void);

int main()
{
    int opcion;

    do
    {
        printf("\n***** MENU *****\n");
        printf("1. Cargar personas\n2. Listar\n3. Contar registros\n4. Ver persona por numero\n0. Salir\n");
        printf("Opcion: ");
        if (scanf("%d", &opcion) != 1)   /* si escriben una letra, scanf devuelve 0 */
            opcion = -1;
        limpiar_buffer();

        switch (opcion)
        {
        case 1: cargar(); break;
        case 2: listar(); break;
        case 3: printf("Hay %d registros\n", contar()); break;
        case 4: ver_por_numero(); break;
        case 0: printf("Hasta luego\n"); break;
        default: printf("Opcion invalida\n");
        }
    } while (opcion != 0);

    return 0;
}

void limpiar_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void cargar(void)
{
    FILE *archivo;
    Registro persona;
    char tecla;

    archivo = fopen(ARCHIVO, "ab");   /* "ab" = append binario: agrega al final */
    if (archivo == NULL)
    {
        printf("Error en la apertura del archivo\n");
        return;
    }

    do
    {
        printf("Nombre: ");
        fgets(persona.nombre, sizeof(persona.nombre), stdin);   /* acepta espacios, a diferencia de scanf("%s") */
        persona.nombre[strcspn(persona.nombre, "\n")] = '\0';

        printf("Edad: ");
        scanf("%d", &persona.edad);
        limpiar_buffer();

        /* direccion | tamanio del struct | 1 registro | archivo */
        fwrite(&persona, sizeof(Registro), 1, archivo);

        printf("Desea continuar (s/n): ");
        scanf(" %c", &tecla);
        limpiar_buffer();
    } while (tecla == 's' || tecla == 'S');

    fclose(archivo);   /* recien aca se asegura que todo quedo en el disco */
}

void listar(void)
{
    FILE *archivo;
    Registro persona;

    archivo = fopen(ARCHIVO, "rb");
    if (archivo == NULL)
    {
        printf("Todavia no hay nada guardado\n");
        return;
    }

    printf("\n%-25s %s\n", "NOMBRE", "EDAD");

    fread(&persona, sizeof(Registro), 1, archivo);   /* LECTURA ADELANTADA */
    while (!feof(archivo))
    {
        printf("%-25s %d\n", persona.nombre, persona.edad);
        fread(&persona, sizeof(Registro), 1, archivo);   /* leo el siguiente antes de volver a preguntar */
    }

    fclose(archivo);
}

int contar(void)
{
    FILE *archivo;
    int cant_reg;

    archivo = fopen(ARCHIVO, "rb");
    if (archivo == NULL)
        return 0;

    fseek(archivo, 0, SEEK_END);                         /* voy al final */
    cant_reg = (int)(ftell(archivo) / sizeof(Registro)); /* bytes totales / bytes de uno */

    fclose(archivo);
    return cant_reg;
}

/* acceso DIRECTO: salto al registro sin leer los anteriores */
void ver_por_numero(void)
{
    FILE *archivo;
    Registro persona;
    int n, total = contar();

    if (total == 0)
    {
        printf("No hay registros\n");
        return;
    }

    printf("Numero de persona (1 a %d): ", total);
    scanf("%d", &n);
    limpiar_buffer();

    if (n < 1 || n > total)
    {
        printf("Fuera de rango\n");
        return;
    }

    archivo = fopen(ARCHIVO, "rb");
    if (archivo == NULL)
        return;

    fseek(archivo, (long)(n - 1) * sizeof(Registro), SEEK_SET);   /* el primero es el 0 */
    fread(&persona, sizeof(Registro), 1, archivo);
    printf("Persona %d: %s, %d anios\n", n, persona.nombre, persona.edad);

    fclose(archivo);
}
