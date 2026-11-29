/*
 * cola.c
 * La cola (FIFO) del profe Pecora (Estructura y Base de Datos/colas/colas.c),
 * misma logica y mismos nombres de funciones, con estos cambios:
 *  - sin conio.h / getch / system("cls") para que compile en cualquier lado
 *  - BUG corregido: en "case 2" faltaban llaves. Si la cola estaba vacia
 *    igual se llamaba a dato_eliminado(r) con r sin cargar (mostraba basura).
 *  - se chequea el NULL de malloc
 */

#include <stdio.h>
#include <stdlib.h>   /* malloc, free (el profe incluye malloc.h, que no es estandar) */

typedef struct elemento
{
    int dato;
    struct elemento *sig;
} nodo;

void acolar(nodo r, nodo **p, nodo **q);
nodo *nuevonodo(nodo r);
nodo desacolar(nodo **p);
void listar(nodo *p);
void vaciar(nodo **p);
int esta_vacia(nodo *p);
int menu(void);

int main()
{
    nodo *p = NULL;   /* frente de la cola */
    nodo *q = NULL;   /* final de la cola */
    nodo r;           /* nodo "suelto" para pasar datos */
    int op;

    do
    {
        op = menu();
        switch (op)
        {
        case 1:
            printf("Ingrese un nro.: ");
            scanf("%d", &r.dato);
            acolar(r, &p, &q);   /* &p y &q: la funcion puede CAMBIAR a donde apuntan */
            break;
        case 2:
            if (!esta_vacia(p))
            {
                r = desacolar(&p);
                printf("Valor eliminado: %d\n", r.dato);
            }
            break;
        case 3:
            if (!esta_vacia(p))
            {
                printf("Contenido de la cola (frente -> final):\n");
                listar(p);
            }
            break;
        case 4:
            if (!esta_vacia(p))
            {
                vaciar(&p);
                printf("Cola vaciada\n");
            }
            break;
        }
    } while (op != 5);

    vaciar(&p);   /* antes de salir, libero lo que quede */
    return 0;
} /* CIERRA MAIN */

/* pide memoria para UN nodo y le copia el dato */
nodo *nuevonodo(nodo r)
{
    nodo *x = (nodo *)malloc(sizeof(nodo));
    if (x == NULL)
    {
        printf("Sin memoria\n");
        exit(1);
    }
    x->dato = r.dato;   /* x es puntero -> uso flecha */
    x->sig = NULL;      /* va a ser el ultimo, no tiene siguiente */
    return x;
}

/* agrega al FINAL */
void acolar(nodo r, nodo **p, nodo **q)
{
    nodo *nuevo = nuevonodo(r);

    if (*p == NULL)        /* cola vacia: el nuevo es tambien el frente */
        *p = nuevo;
    else
        (*q)->sig = nuevo; /* el que era ultimo ahora apunta al nuevo */

    *q = nuevo;            /* en los dos casos, el nuevo es el ultimo */
}

/* saca del FRENTE y devuelve una copia del nodo sacado */
nodo desacolar(nodo **p)
{
    nodo r, *aux;

    r = **p;          /* copio el contenido del frente */
    aux = *p;         /* me guardo la direccion para liberarla */
    *p = (*p)->sig;   /* el frente pasa a ser el siguiente */
    free(aux);
    return r;
}

/* recorrido RECURSIVO como lo hizo el profe: imprimo y sigo con el siguiente */
void listar(nodo *p)
{
    if (p)   /* caso base: p == NULL -> no hago nada */
    {
        printf("\t%d\n", p->dato);
        listar(p->sig);
    }
}

void vaciar(nodo **p)
{
    nodo *aux;
    while (*p != NULL)
    {
        aux = *p;
        *p = (*p)->sig;
        free(aux);
    }
}

/* reemplaza a verificar() del profe, sin pausas de conio */
int esta_vacia(nodo *p)
{
    if (p == NULL)
    {
        printf("Cola vacia!\n");
        return 1;
    }
    return 0;
}

int menu(void)
{
    int op;
    do
    {
        printf("\n--- Menu principal ---\n");
        printf("1. Acolar\n2. Desacolar\n3. Listar\n4. Vaciar\n5. Salir\n");
        printf("Opcion nro.: ");
        if (scanf("%d", &op) != 1)
        {
            while (getchar() != '\n')
                ;
            op = 0;
        }
    } while (op < 1 || op > 5);
    return op;
}
