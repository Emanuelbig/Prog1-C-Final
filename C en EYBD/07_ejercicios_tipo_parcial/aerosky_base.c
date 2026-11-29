/*
 * aerosky_base.c
 * "Sistema de Gestion de Reservas para AeroSky Airlines"
 * (Repaso programacion/Final Programacion.pdf: el que dio Pecora el primer dia de EyBD).
 *
 * Opciones 1, 2 y 3 hechas (version arreglada de tu ejercicioRepasoProgramacion.c,
 * que no compilaba porque a reservarAsiento le faltaba una llave de cierre).
 *
 * >>> La opcion 4 (consultarReservas) TE TOCA A VOS. <<<
 * Pistas en enunciados.md. Cuando la tengas, pasamela y la revisamos.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int fila;
    char columna;
    int ocupado;          /* 0 = libre, 1 = ocupado */
    char pasajero[50];
} Asiento;

#define FILAS 25
#define COLUMNAS 4

void inicializarAsientos(Asiento avion[][COLUMNAS]);
void pausa(void);
int menu(void);
void reservarAsiento(Asiento avion[][COLUMNAS]);
void cancelarReserva(Asiento avion[][COLUMNAS]);
void mostrarEstado(Asiento avion[][COLUMNAS]);
void consultarReservas(Asiento avion[][COLUMNAS]);
int pedirAsiento(int *fila, int *col);
void limpiar_buffer(void);

int main()
{
    int op;
    Asiento avion[FILAS][COLUMNAS];   /* matriz de structs: 25 filas x 4 columnas */

    inicializarAsientos(avion);

    do
    {
        op = menu();
        switch (op)
        {
        case 1: reservarAsiento(avion); break;
        case 2: cancelarReserva(avion); break;
        case 3: mostrarEstado(avion); break;
        case 4: consultarReservas(avion); break;
        }
        if (op != 5)
            pausa();
    } while (op != 5);

    return 0;
}

void limpiar_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void pausa(void)
{
    printf("\nPresione Enter para continuar...");
    getchar();
}

/* menu del enunciado (el profe le dejo el titulo "ESTACIONAMIENTO", copiado de otro ejercicio) */
int menu(void)
{
    int op;
    do
    {
        printf("\n\t MENU DE RESERVAS - AEROSKY AIRLINES\n");
        printf("\n 1. Reservar un asiento\n");
        printf(" 2. Cancelar una reserva\n");
        printf(" 3. Mostrar asientos ocupados y libres\n");
        printf(" 4. Consultar reservas por pasajero\n");
        printf(" 5. Salir\n");
        printf(" Ingrese una opcion [1-5]: ");
        if (scanf("%d", &op) != 1)
            op = 0;
        limpiar_buffer();
    } while (op < 1 || op > 5);
    return op;
}

void inicializarAsientos(Asiento avion[][COLUMNAS])
{
    int i, j;
    for (i = 0; i < FILAS; i++)
    {
        for (j = 0; j < COLUMNAS; j++)
        {
            avion[i][j].fila = i + 1;          /* la fila 1 esta en el indice 0 */
            avion[i][j].columna = 'A' + j;     /* 'A'+0='A', 'A'+1='B'... */
            avion[i][j].ocupado = 0;
            strcpy(avion[i][j].pasajero, "");
        }
    }
}

/* Pide fila (1-25) y columna (A-D). Devuelve 1 si es valido y deja en
   *fila y *col los INDICES de la matriz (ya restados). 0 si es invalido. */
int pedirAsiento(int *fila, int *col)
{
    int f;
    char c;

    printf("Numero de fila (1-%d): ", FILAS);
    if (scanf("%d", &f) != 1)
    {
        limpiar_buffer();
        return 0;
    }
    printf("Columna (A-D): ");
    scanf(" %c", &c);
    limpiar_buffer();

    if (c >= 'a' && c <= 'd')
        c = c - 32;   /* acepto minuscula */

    if (f < 1 || f > FILAS || c < 'A' || c > 'D')
        return 0;

    *fila = f - 1;
    *col = c - 'A';   /* 'C' - 'A' = 2 */
    return 1;
}

/* "Si esta ocupado, informar al usuario y permitirle elegir otro asiento" */
void reservarAsiento(Asiento avion[][COLUMNAS])
{
    int f, c, listo = 0;

    while (!listo)
    {
        if (!pedirAsiento(&f, &c))
        {
            printf("Asiento invalido. Intente de nuevo.\n");
        }
        else if (avion[f][c].ocupado)
        {
            printf("El asiento %d%c esta ocupado por %s. Elija otro.\n",
                   avion[f][c].fila, avion[f][c].columna, avion[f][c].pasajero);
        }
        else
        {
            printf("Nombre del pasajero: ");
            fgets(avion[f][c].pasajero, sizeof(avion[f][c].pasajero), stdin);   /* nombre con espacios */
            avion[f][c].pasajero[strcspn(avion[f][c].pasajero, "\n")] = '\0';
            avion[f][c].ocupado = 1;
            printf("Reserva realizada para %s en el asiento %d%c.\n",
                   avion[f][c].pasajero, avion[f][c].fila, avion[f][c].columna);
            listo = 1;
        }
    }
}

void cancelarReserva(Asiento avion[][COLUMNAS])
{
    int f, c;

    if (!pedirAsiento(&f, &c))
    {
        printf("Asiento invalido.\n");
        return;
    }
    if (!avion[f][c].ocupado)
    {
        printf("El asiento ya estaba libre.\n");
        return;
    }
    avion[f][c].ocupado = 0;
    strcpy(avion[f][c].pasajero, "");
    printf("Reserva cancelada para el asiento %d%c.\n", avion[f][c].fila, avion[f][c].columna);
}

void mostrarEstado(Asiento avion[][COLUMNAS])
{
    int i, j;
    printf("\nEstado del avion:\n");
    for (i = 0; i < FILAS; i++)
    {
        for (j = 0; j < COLUMNAS; j++)
        {
            printf("%2d%c: ", avion[i][j].fila, avion[i][j].columna);
            if (avion[i][j].ocupado)
                printf("%-15.15s ", avion[i][j].pasajero);   /* .15 corta a 15 letras */
            else
                printf("%-15s ", "libre");
        }
        printf("\n");
    }
}

/* ===================== TE TOCA ===================== */
/* 4. Buscar reservas por pasajero:
      - pedir el nombre de un pasajero
      - mostrar todos los asientos reservados a su nombre, si existen
      - informar cuantos asientos estan libres y cuantos ocupados en total */
void consultarReservas(Asiento avion[][COLUMNAS])
{
    (void)avion;   /* esta linea es solo para que el compilador no avise; borrala */
    printf("(opcion 4 pendiente: completala vos)\n");
}
