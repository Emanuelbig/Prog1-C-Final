/*
 * malloc_enteros.c
 * Ejemplo practico del PDF "Asignacion dinamica de memoria":
 * el usuario dice cuantos enteros quiere, se pide esa memoria, se cargan,
 * se muestran y se libera. Despues lo mismo con calloc.
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc, calloc, free */

int main()
{
    int n, i;
    int *array;
    int *ceros;

    printf("Ingrese la cantidad de enteros: ");
    scanf("%d", &n);

    if (n <= 0)
    {
        printf("Tiene que ser mayor a 0\n");
        return 1;
    }

    /* 1 y 2: puntero + malloc (n lugares del tamanio de un int) */
    array = (int *)malloc(n * sizeof(int));

    /* 3: validar */
    if (array == NULL)
    {
        printf("Error: no se pudo reservar memoria.\n");
        return 1;
    }

    /* 4: usarlo como un arreglo comun */
    for (i = 0; i < n; i++)
    {
        printf("Ingrese el valor %d: ", i + 1);
        scanf("%d", &array[i]);
    }

    printf("\nValores ingresados: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", array[i]);          /* array[i] es lo mismo que *(array + i) */
    }
    printf("\n");

    /* 5: liberar */
    free(array);
    array = NULL;   /* evita puntero colgante */

    /* ---- calloc: igual, pero arranca todo en 0 (malloc arranca con basura) ---- */
    ceros = (int *)calloc(n, sizeof(int));   /* OJO: calloc recibe (cantidad, tamanio) separados */
    if (ceros == NULL)
    {
        printf("Error: no se pudo reservar memoria.\n");
        return 1;
    }

    printf("Con calloc, sin cargar nada: ");
    for (i = 0; i < n; i++)
    {
        printf("%d ", ceros[i]);   /* todos 0 */
    }
    printf("\n");

    free(ceros);
    ceros = NULL;

    return 0;
}
