/*
 * amplitud_termica.c
 * Ejercicio_01 de EyBD (Pecora): Sistema de registros de temperatura por ciudad.
 * Enunciado resumido en enunciados.md.
 *
 * Es la MISMA estructura que la resolucion del profe
 * (1er Parcial/amplitudTermicaPorElProfe.c): archivo "wb+" abierto en el main,
 * funciones cargar / mostrar / maxamp / error / tecla que reciben FILE*.
 * Cambios: sin conio.h, nombre con fgets, y se avisa si max < min.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int cod_ciu;
    char nom_ciu[30];
    float t_min;
    float t_max;
    float dif_t;
} registro;

float mostrar(FILE *x);
void tecla(void);
void cargar(FILE *x);
void maxamp(FILE *x, float y);
int error(char *x);
void limpiar_buffer(void);

int main()
{
    FILE *arch;
    float max;
    char *nomarch = "temp.dat";

    /* wb+ : crea de cero y permite escribir Y leer con el mismo puntero */
    if ((arch = fopen(nomarch, "wb+")) == NULL)
        exit(error(nomarch));

    printf("El archivo %s ha sido abierto para escritura!\n", nomarch);
    cargar(arch);

    max = mostrar(arch);
    printf("\nLa amplitud maxima es %.2f y corresponde a:\n", max);
    maxamp(arch, max);   /* puede haber mas de una ciudad empatada */

    tecla();
    fclose(arch);
    return 0;
}

int error(char *x)
{
    fprintf(stderr, "No se pudo abrir el archivo %s\n", x);
    return 1;
}

void limpiar_buffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

void tecla(void)
{
    printf("\nPresione Enter para continuar...");
    getchar();
}

void cargar(FILE *x)
{
    int codc, c;
    registro r;

    printf("\nIngrese codigo de ciudad (0 para terminar): ");
    if (scanf("%d", &codc) != 1)   /* si escriben letras (o se corta la entrada) termino la carga */
        codc = 0;
    limpiar_buffer();

    while (codc)   /* while (codc != 0) */
    {
        /* 1. me fijo si el codigo ya existe */
        rewind(x);
        c = 0;
        fread(&r, sizeof(registro), 1, x);
        while (!feof(x))
        {
            if (r.cod_ciu == codc)
            {
                c = 1;
                break;
            }
            fread(&r, sizeof(registro), 1, x);
        }

        if (c == 1)
        {
            printf("El registro de la ciudad ya fue ingresado!\n");
        }
        else
        {
            /* 2. no existe: me paro al final y lo cargo */
            fseek(x, 0L, SEEK_END);
            r.cod_ciu = codc;

            printf("Ingrese nombre de la ciudad: ");
            fgets(r.nom_ciu, sizeof(r.nom_ciu), stdin);
            r.nom_ciu[strcspn(r.nom_ciu, "\n")] = '\0';

            /* 3. validar temperaturas: repite mientras la maxima no sea mayor */
            do
            {
                printf("Ingrese temperatura minima: ");
                scanf("%f", &r.t_min);
                printf("Ingrese temperatura maxima: ");
                scanf("%f", &r.t_max);
                if (r.t_max <= r.t_min)
                    printf("ERROR: la maxima tiene que ser mayor a la minima\n");
            } while (r.t_max <= r.t_min);
            limpiar_buffer();

            r.dif_t = r.t_max - r.t_min;   /* amplitud termica */
            fwrite(&r, sizeof(registro), 1, x);
        }

        printf("\nIngrese codigo de ciudad (0 para terminar): ");
        if (scanf("%d", &codc) != 1)   /* si escriben letras (o se corta la entrada) termino la carga */
            codc = 0;
        limpiar_buffer();
    }
}

/* muestra la tabla y DEVUELVE la amplitud maxima */
float mostrar(FILE *x)
{
    registro r;
    float maxi = 0;

    rewind(x);
    printf("\n\t\tESTADISTICA DE TEMPERATURA DE CIUDADES\n\n");
    printf(" %-6s%-20s%8s%8s%10s\n", "COD", "CIUDAD", "MINIMA", "MAXIMA", "AMPLITUD");

    fread(&r, sizeof(registro), 1, x);
    while (!feof(x))
    {
        if (r.dif_t > maxi)
            maxi = r.dif_t;
        printf(" %-6d%-20s%8.2f%8.2f%10.2f\n", r.cod_ciu, r.nom_ciu, r.t_min, r.t_max, r.dif_t);
        fread(&r, sizeof(registro), 1, x);
    }
    return maxi;
}

/* segunda pasada: imprime TODAS las ciudades cuya amplitud es la maxima */
void maxamp(FILE *x, float y)
{
    registro r;

    rewind(x);
    fread(&r, sizeof(registro), 1, x);
    while (!feof(x))
    {
        if (r.dif_t == y)
            printf("  %s\n", r.nom_ciu);
        fread(&r, sizeof(registro), 1, x);
    }
}
