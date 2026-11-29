/*
   ejemplo_malloc.c
   Ejemplo para entender malloc y free:
   un string que ocupa exactamente lo que el usuario escribio (como VARCHAR).
*/

#include "../tp final programacion 1/utiles.h"

#define CANT_PERSONAS 3

int main()
{
    // ---------------------------------------------------------------
    // PARTE 1: un solo nombre
    // ---------------------------------------------------------------

    char buffer[100];   // array grande y TEMPORAL, solo para leer
    char *nombre;       // puntero: todavia no apunta a ningun lugar

    leerCadena(buffer, sizeof(buffer), "Ingrese su nombre: ");

    // Pedimos la memoria justa: las letras + 1 para el '\0'
    nombre = malloc(strlen(buffer) + 1);

    // malloc devuelve NULL si no hay memoria disponible
    if (nombre == NULL)
    {
        printf("Error: no hay memoria suficiente.\n");
        return 1;
    }

    // Copiamos el texto del buffer al lugar que pedimos
    strcpy(nombre, buffer);

    printf("\nHola %s!\n", nombre);
    printf("El buffer ocupa siempre %d bytes.\n", (int)sizeof(buffer));
    printf("Tu nombre ocupa solo %d bytes (%d letras + 1 del '\\0').\n\n",
           (int)(strlen(nombre) + 1), (int)strlen(nombre));

    // Devolvemos la memoria: cada malloc tiene que tener su free
    free(nombre);
    nombre = NULL;      // buena practica: no dejar el puntero apuntando a memoria liberada


    // ---------------------------------------------------------------
    // PARTE 2: varios nombres, cada uno con su tamano justo
    // ---------------------------------------------------------------

    char *personas[CANT_PERSONAS];   // array de punteros, uno por persona
    int totalBytes = 0;
    int i;

    for (i = 0; i < CANT_PERSONAS; i++)
    {
        printf("Persona %d - ", i + 1);
        leerCadena(buffer, sizeof(buffer), "nombre: ");

        personas[i] = malloc(strlen(buffer) + 1);
        if (personas[i] == NULL)
        {
            printf("Error: no hay memoria suficiente.\n");
            return 1;
        }
        strcpy(personas[i], buffer);

        totalBytes += strlen(personas[i]) + 1;
    }

    printf("\nPersonas cargadas:\n");
    for (i = 0; i < CANT_PERSONAS; i++)
        printf("  %d. %-15s (%d bytes)\n", i + 1, personas[i], (int)(strlen(personas[i]) + 1));

    printf("\nCon malloc ocupan en total: %d bytes\n", totalBytes);
    printf("Con char nombres[%d][100] ocuparian: %d bytes\n",
           CANT_PERSONAS, CANT_PERSONAS * 100);

    // Liberamos cada uno: hubo un malloc por persona, entonces un free por persona
    for (i = 0; i < CANT_PERSONAS; i++)
    {
        free(personas[i]);
        personas[i] = NULL;
    }

    return 0;
}
