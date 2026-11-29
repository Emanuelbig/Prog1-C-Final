/*
 * gestion_ventas.c
 * Ejercicio_02 de EyBD (Pecora): Sistema para gestion de ventas.
 * Enunciado resumido en enunciados.md.
 *
 * Usa los structs TAL CUAL los da el enunciado (regarti / regcli) y los
 * vectores de datos predefinidos del enunciado.
 *
 * Flujo:
 *  1) inicializar(): vuelca los vectores a clientes.dat y articulos.dat ("wb")
 *  2) mostrar(): lista los dos archivos
 *  3) ventas(): por cada factura (0 = fin) se elige cliente y se cargan
 *     articulos (0 = fin de la factura). Se valida el stock, se descuenta,
 *     se suma la facturacion del articulo y la cuenta del cliente. ("rb+")
 *  4) mostrar() de nuevo para ver como quedo
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CANT_CLI 5
#define CANT_ART 6

typedef struct
{
    int cod_art;
    char nom_art[20];
    float pre_art;
    int sto_art;
    float fact_art;
} regarti;

typedef struct
{
    int cod_cli;
    char nom_cli[20];
    float cuenta;
} regcli;

int error(char *x);
void tecla(void);
void inicializar(void);
void mostrar(void);
void ventas(void);
long buscar_cliente(FILE *x, int cod, regcli *r);
long buscar_articulo(FILE *x, int cod, regarti *r);

int main()
{
    inicializar();
    mostrar();
    tecla();

    ventas();

    printf("\n===== ESTADO DESPUES DE LAS VENTAS =====\n");
    mostrar();
    return 0;
}

int error(char *x)
{
    fprintf(stderr, "No se pudo abrir el archivo %s\n", x);
    return 1;
}

void tecla(void)
{
    printf("\nPresione Enter para continuar...");
    while (getchar() != '\n')
        ;
}

/* Carga los datos predefinidos del enunciado en los dos .dat */
void inicializar(void)
{
    char nomcli[][20] = {"LOPEZ", "RODRIGUEZ", "GARCIA", "MARTINEZ", "RAMIREZ"};
    char nomart[][20] = {"COCA COLA", "AGUA TONICA", "N.FANTA", "SPRITE", "POMELO", "MANDARINA"};
    float pre[] = {2000.70, 3000.75, 3000.66, 2000.80, 2000.89, 3000.01};
    int sto[] = {73, 120, 76, 34, 77, 98};

    FILE *cli, *art;
    regcli c;
    regarti a;
    int i;

    if ((cli = fopen("clientes.dat", "wb")) == NULL)
        exit(error("clientes.dat"));
    if ((art = fopen("articulos.dat", "wb")) == NULL)
        exit(error("articulos.dat"));

    for (i = 0; i < CANT_CLI; i++)
    {
        c.cod_cli = i + 1;               /* codigos 1..5 */
        strcpy(c.nom_cli, nomcli[i]);    /* las cadenas se copian con strcpy, no con = */
        c.cuenta = 0;
        fwrite(&c, sizeof(regcli), 1, cli);
    }

    for (i = 0; i < CANT_ART; i++)
    {
        a.cod_art = 100 + i;             /* codigos 100..105 */
        strcpy(a.nom_art, nomart[i]);
        a.pre_art = pre[i];
        a.sto_art = sto[i];
        a.fact_art = 0;
        fwrite(&a, sizeof(regarti), 1, art);
    }

    fclose(cli);
    fclose(art);
    printf("Archivos de clientes y articulos inicializados.\n");
}

void mostrar(void)
{
    FILE *cli, *art;
    regcli c;
    regarti a;

    if ((cli = fopen("clientes.dat", "rb")) == NULL)
        exit(error("clientes.dat"));
    if ((art = fopen("articulos.dat", "rb")) == NULL)
        exit(error("articulos.dat"));

    printf("\n%25s\n", "DATOS CLIENTES");
    printf("%-6s %-15s %12s\n", "COD", "NOMBRE", "CUENTA");
    fread(&c, sizeof(regcli), 1, cli);
    while (!feof(cli))
    {
        printf("%-6d %-15s %12.2f\n", c.cod_cli, c.nom_cli, c.cuenta);
        fread(&c, sizeof(regcli), 1, cli);
    }

    printf("\n%30s\n", "DATOS ARTICULOS");
    printf("%-6s %-15s %10s %6s %12s\n", "COD", "NOMBRE", "PRECIO", "STOCK", "FACTURADO");
    fread(&a, sizeof(regarti), 1, art);
    while (!feof(art))
    {
        printf("%-6d %-15s %10.2f %6d %12.2f\n", a.cod_art, a.nom_art, a.pre_art, a.sto_art, a.fact_art);
        fread(&a, sizeof(regarti), 1, art);
    }

    fclose(cli);
    fclose(art);
}

/* Devuelve la POSICION (0, 1, 2...) del cliente en el archivo, o -1 si no esta.
   Con la posicion despues hago fseek(pos * sizeof, SEEK_SET) para pisarlo. */
long buscar_cliente(FILE *x, int cod, regcli *r)
{
    long pos = 0;

    rewind(x);
    fread(r, sizeof(regcli), 1, x);   /* r ya es un puntero: sin & */
    while (!feof(x))
    {
        if (r->cod_cli == cod)
            return pos;
        pos++;
        fread(r, sizeof(regcli), 1, x);
    }
    return -1;
}

long buscar_articulo(FILE *x, int cod, regarti *r)
{
    long pos = 0;

    rewind(x);
    fread(r, sizeof(regarti), 1, x);
    while (!feof(x))
    {
        if (r->cod_art == cod)
            return pos;
        pos++;
        fread(r, sizeof(regarti), 1, x);
    }
    return -1;
}

void ventas(void)
{
    FILE *cli, *art;
    regcli c;
    regarti a;
    int factura, cod, cant;
    long pos_cli, pos_art;
    float total, subtotal;

    /* rb+ : leer y MODIFICAR sin borrar */
    if ((cli = fopen("clientes.dat", "rb+")) == NULL)
        exit(error("clientes.dat"));
    if ((art = fopen("articulos.dat", "rb+")) == NULL)
        exit(error("articulos.dat"));

    printf("\nNumero de factura (0 para terminar): ");
    if (scanf("%d", &factura) != 1)   /* letras o fin de entrada = terminar */
        factura = 0;

    while (factura != 0)
    {
        /* ---- cliente ---- */
        printf("Codigo de cliente (1 a %d): ", CANT_CLI);
        if (scanf("%d", &cod) != 1)
            cod = 0;
        pos_cli = buscar_cliente(cli, cod, &c);

        if (pos_cli == -1)
        {
            printf("El cliente no existe.\n");
        }
        else
        {
            printf("Cliente: %s\n", c.nom_cli);
            total = 0;

            /* ---- articulos de la factura ---- */
            printf("  Codigo de articulo (100 a %d, 0 cierra la factura): ", 100 + CANT_ART - 1);
            if (scanf("%d", &cod) != 1)
                cod = 0;
            while (cod != 0)
            {
                pos_art = buscar_articulo(art, cod, &a);
                if (pos_art == -1)
                {
                    printf("  El articulo no existe.\n");
                }
                else
                {
                    printf("  %s | precio %.2f | stock %d. Cantidad: ", a.nom_art, a.pre_art, a.sto_art);
                    scanf("%d", &cant);

                    if (cant <= 0 || cant > a.sto_art)
                    {
                        printf("  Stock insuficiente (o cantidad invalida). No se registra.\n");
                    }
                    else
                    {
                        subtotal = cant * a.pre_art;
                        a.sto_art -= cant;          /* baja el stock */
                        a.fact_art += subtotal;     /* sube la facturacion del articulo */
                        total += subtotal;

                        fseek(art, pos_art * (long)sizeof(regarti), SEEK_SET);   /* voy al registro */
                        fwrite(&a, sizeof(regarti), 1, art);                     /* y lo piso */
                        fflush(art);
                        printf("  Subtotal: %.2f\n", subtotal);
                    }
                }
                printf("  Codigo de articulo (0 cierra la factura): ");
                if (scanf("%d", &cod) != 1)
                    cod = 0;
            }

            /* ---- actualizo la cuenta del cliente con el total de la factura ---- */
            c.cuenta += total;
            fseek(cli, pos_cli * (long)sizeof(regcli), SEEK_SET);
            fwrite(&c, sizeof(regcli), 1, cli);
            fflush(cli);
            printf("Factura %d - %s - TOTAL: %.2f\n", factura, c.nom_cli, total);
        }

        printf("\nNumero de factura (0 para terminar): ");
        if (scanf("%d", &factura) != 1)   /* letras o fin de entrada = terminar */
            factura = 0;
    }

    fclose(cli);
    fclose(art);
}
