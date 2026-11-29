/*
 * arreglo_structs.c
 * Arreglo de structs con memoria dinamica (tu "Torneo de Videojuegos",
 * 1er Parcial/ejercicioInventado.c, sin la parte de archivos).
 *
 * Se pregunta cuantos jugadores hay, se pide la memoria justa, se cargan,
 * se busca el de mayor puntaje y se libera.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    char nombre[30];
    int puntaje;
} Jugador;

void limpiar_buffer(void);
void cargar_jugadores(Jugador *v, int cantidad);
int posicion_del_mejor(Jugador *v, int cantidad);

int main()
{
    Jugador *jugadores;
    int cantidad, mejor;

    printf("Cuantos jugadores vas a registrar? ");
    scanf("%d", &cantidad);
    limpiar_buffer();   /* saco el Enter que dejo el scanf */

    if (cantidad <= 0)
    {
        printf("No hay nada para cargar\n");
        return 0;
    }

    jugadores = (Jugador *)malloc(cantidad * sizeof(Jugador));   /* sizeof del STRUCT entero */
    if (jugadores == NULL)
    {
        printf("La compu no nos dio memoria\n");
        return 1;
    }

    cargar_jugadores(jugadores, cantidad);

    mejor = posicion_del_mejor(jugadores, cantidad);
    printf("\nGanador: %s con %d puntos\n", jugadores[mejor].nombre, jugadores[mejor].puntaje);

    free(jugadores);
    jugadores = NULL;

    return 0;
}

/* vacia lo que haya quedado en el teclado hasta el Enter (reemplazo portable de fflush(stdin)) */
void limpiar_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* recibe el puntero al primer jugador: adentro se usa como arreglo */
void cargar_jugadores(Jugador *v, int cantidad)
{
    int i;
    for (i = 0; i < cantidad; i++)
    {
        printf("Nombre del jugador %d: ", i + 1);
        fgets(v[i].nombre, sizeof(v[i].nombre), stdin);    /* aca SI sirve sizeof: nombre es un arreglo */
        v[i].nombre[strcspn(v[i].nombre, "\n")] = '\0';

        printf("Puntaje de %s: ", v[i].nombre);
        scanf("%d", &v[i].puntaje);
        limpiar_buffer();
    }
}

/* busqueda del maximo: guardo la POSICION, no el valor, asi despues tengo todo el struct */
int posicion_del_mejor(Jugador *v, int cantidad)
{
    int i, pos = 0;
    for (i = 1; i < cantidad; i++)
    {
        if (v[i].puntaje > v[pos].puntaje)
            pos = i;
    }
    return pos;
}
