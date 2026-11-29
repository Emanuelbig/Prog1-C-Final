/*
 * clientes_buscar_modificar.c
 * Estilo del profe Pecora: el archivo se abre UNA vez en el main ("rb+", y si
 * no existe se crea con "wb+") y se le pasa FILE* a cada funcion.
 *
 *  1) Alta de cliente      -> controla que el codigo NO exista (patron amplitud termica)
 *  2) Listado              -> rewind + lectura adelantada
 *  3) Cargar una compra    -> busca por codigo y MODIFICA el saldo:
 *                             fseek(-(long)sizeof, SEEK_CUR) + fwrite
 *
 * Usa el struct regcli del Ejercicio_02 (Gestion de ventas).
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NOMARCH "clientes_demo.dat"

typedef struct
{
    int cod_cli;
    char nom_cli[20];
    float cuenta;
} regcli;

int error(char *x);
void limpiar_buffer(void);
int buscar(FILE *x, int codigo, regcli *encontrado);
void alta(FILE *x);
void listar(FILE *x);
void cargar_compra(FILE *x);

int main()
{
    FILE *arch;
    int op;

    /* "rb+" no crea el archivo: si no existe, lo creo con "wb+" */
    if ((arch = fopen(NOMARCH, "rb+")) == NULL)
        if ((arch = fopen(NOMARCH, "wb+")) == NULL)
            exit(error(NOMARCH));

    do
    {
        printf("\n1. Alta  2. Listar  3. Cargar compra  0. Salir\nOpcion: ");
        if (scanf("%d", &op) != 1)
            op = -1;
        limpiar_buffer();

        switch (op)
        {
        case 1: alta(arch); break;
        case 2: listar(arch); break;
        case 3: cargar_compra(arch); break;
        }
    } while (op != 0);

    fclose(arch);
    return 0;
}

/* como la del profe: muestra el error y devuelve 1 para usar exit(error(...)) */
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

/* Busca secuencialmente. Si lo encuentra devuelve 1, copia el registro en
   *encontrado y deja el cursor JUSTO DESPUES de ese registro. Si no, devuelve 0. */
int buscar(FILE *x, int codigo, regcli *encontrado)
{
    regcli r;

    rewind(x);   /* siempre arrancar desde el principio */
    fread(&r, sizeof(regcli), 1, x);
    while (!feof(x))
    {
        if (r.cod_cli == codigo)
        {
            *encontrado = r;
            return 1;
        }
        fread(&r, sizeof(regcli), 1, x);
    }
    return 0;
}

void alta(FILE *x)
{
    regcli r;
    int codigo;

    printf("Codigo de cliente: ");
    scanf("%d", &codigo);
    limpiar_buffer();

    if (buscar(x, codigo, &r))
    {
        printf("Ese codigo ya existe (%s). No se puede repetir.\n", r.nom_cli);
        return;
    }

    r.cod_cli = codigo;
    printf("Nombre: ");
    fgets(r.nom_cli, sizeof(r.nom_cli), stdin);
    r.nom_cli[strcspn(r.nom_cli, "\n")] = '\0';
    r.cuenta = 0;

    fseek(x, 0L, SEEK_END);   /* me paro al final para agregar */
    fwrite(&r, sizeof(regcli), 1, x);
    printf("Cliente guardado.\n");
}

void listar(FILE *x)
{
    regcli r;

    rewind(x);
    printf("\n%-6s %-20s %10s\n", "COD", "NOMBRE", "CUENTA");
    fread(&r, sizeof(regcli), 1, x);
    while (!feof(x))
    {
        printf("%-6d %-20s %10.2f\n", r.cod_cli, r.nom_cli, r.cuenta);
        fread(&r, sizeof(regcli), 1, x);
    }
}

void cargar_compra(FILE *x)
{
    regcli r;
    int codigo;
    float importe;

    printf("Codigo de cliente: ");
    scanf("%d", &codigo);

    if (!buscar(x, codigo, &r))   /* si lo encuentra, el cursor quedo despues de r */
    {
        printf("No existe el cliente %d\n", codigo);
        limpiar_buffer();
        return;
    }

    printf("Importe de la compra para %s: ", r.nom_cli);
    scanf("%f", &importe);
    limpiar_buffer();

    r.cuenta += importe;                              /* 1. cambio en la RAM */
    fseek(x, -(long)sizeof(regcli), SEEK_CUR);        /* 2. retrocedo 1 registro */
    fwrite(&r, sizeof(regcli), 1, x);                 /* 3. lo piso en el disco */
    fflush(x);                                        /* vuelco el buffer (antes del proximo fread) */

    printf("Nueva cuenta de %s: %.2f\n", r.nom_cli, r.cuenta);
}
