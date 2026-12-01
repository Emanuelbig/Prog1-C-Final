#include <stdio.h>

void linea(int x, char c)
{
    int i;
    for (i = 0; i < x; i++)
        printf("%c", c);
    printf("\n");
}

int main(void)
{
    float precios[4] = {2300.5, 900, 1200.0,1000};
    char *productos[4] = {"Yerba", "Galletitas", "Aceite", "Agua"};
    float total = 0;
    int i;

    linea(30, '=');                      // borde de arriba
    printf("      ALMACEN DON PEPE\n");
    linea(30, '=');

    for (i = 0; i < 4; i++) {
        printf("%-15s $%10.2f\n", productos[i], precios[i]);
        total += precios[i];
    }

    linea(30, '-');                      // separador antes del total
    printf("%-15s $%10.2f\n", "TOTAL", total);
    linea(30, '=');                      // borde de abajo

    linea(0, '*');                       // caso borde: 0 caracteres
    printf("fin\n");

    for (i = 1; i <= 4; i++)             // usarla dentro de un for
        linea(i, '*');

    linea(5, ' ');
    linea(3, '#');
    linea(5, ' ');
    linea(3, '#');

    return 0;
}