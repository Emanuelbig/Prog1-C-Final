/*
 * pila.c
 * Pila (LIFO: el ultimo que entra es el primero que sale), mismo estilo que cola.c.
 * A diferencia de la cola, solo hace falta UN puntero: el tope.
 *
 * Este no estaba en tus archivos de EyBD; va por si toman pila junto con cola.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct elemento
{
    int dato;
    struct elemento *sig;
} nodo;

void apilar(int valor, nodo **tope);
int desapilar(nodo **tope);
void listar(nodo *tope);
void vaciar(nodo **tope);

int main()
{
    nodo *tope = NULL;
    int i;

    for (i = 1; i <= 4; i++)
    {
        apilar(i * 10, &tope);
        printf("apile %d\n", i * 10);
    }

    printf("Pila (tope primero):\n");
    listar(tope);   /* 40 30 20 10: salen al reves de como entraron */

    printf("desapile %d\n", desapilar(&tope));   /* 40 */
    printf("desapile %d\n", desapilar(&tope));   /* 30 */

    printf("Queda:\n");
    listar(tope);

    vaciar(&tope);
    return 0;
}

/* push: el nuevo apunta al tope viejo y pasa a ser el tope */
void apilar(int valor, nodo **tope)
{
    nodo *nuevo = (nodo *)malloc(sizeof(nodo));
    if (nuevo == NULL)
    {
        printf("Sin memoria\n");
        exit(1);
    }
    nuevo->dato = valor;
    nuevo->sig = *tope;
    *tope = nuevo;
}

/* pop: saco el del tope. Quien llama tiene que fijarse antes que no este vacia */
int desapilar(nodo **tope)
{
    nodo *aux = *tope;
    int valor = aux->dato;

    *tope = aux->sig;
    free(aux);
    return valor;
}

void listar(nodo *tope)
{
    while (tope != NULL)
    {
        printf("\t%d\n", tope->dato);
        tope = tope->sig;   /* tope es una copia local: mover este no cambia el del main */
    }
}

void vaciar(nodo **tope)
{
    while (*tope != NULL)
        desapilar(tope);
}
