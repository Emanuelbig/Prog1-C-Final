/*
 * abb.c
 * Arbol Binario de Busqueda, PDF "Arboles de busqueda binaria" (Pecora).
 *
 *  - consarbol: insercion del profe (con contador de repetidos)
 *  - buscar, preorden (RID), inorden (IRD), posorden (IDR), altura
 *  - borranodo + sustituir: eliminacion por "la mayor de las menores"
 *    (misma idea que el codigo del PDF, pero usando la propiedad del ABB
 *     para bajar por un solo lado en vez de recorrer los dos)
 *
 * Carga los datos del Ejemplo 1 del PDF: 35, 12, 38, 3, 15, 5, 36, 45, 37, 50
 * y tiene que imprimir los mismos recorridos que las diapositivas.
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct arbol nodo;
struct arbol
{
    int info;
    int cont;
    nodo *izq;
    nodo *der;
};

nodo *nuevo(void);
void consarbol(int x, nodo **y);
nodo *buscar(nodo *a, int x);
void preorden(nodo *a);
void inorden(nodo *a);
void posorden(nodo *a);
int altura(nodo *a);
void sustituir(nodo **x, nodo **y);
void borranodo(int y, nodo **x);
void liberar(nodo *a);

int main()
{
    nodo *raiz = NULL;
    int datos[] = {35, 12, 38, 3, 15, 5, 36, 45, 37, 50};
    int cant = sizeof(datos) / sizeof(datos[0]);
    int i;

    for (i = 0; i < cant; i++)
        consarbol(datos[i], &raiz);

    consarbol(15, &raiz);   /* repetido: no crea nodo, suma cont */

    printf("Pre-orden (RID): ");  preorden(raiz);  printf("\n");
    printf("In-orden  (IRD): ");  inorden(raiz);   printf("\n");
    printf("Pos-orden (IDR): ");  posorden(raiz);  printf("\n");
    printf("Altura: %d niveles\n", altura(raiz));

    if (buscar(raiz, 15) != NULL)
        printf("El 15 esta, se cargo %d veces\n", buscar(raiz, 15)->cont);
    if (buscar(raiz, 99) == NULL)
        printf("El 99 no esta\n");

    borranodo(38, &raiz);   /* tiene 2 hijos: lo reemplaza el 37 (mayor de las menores) */
    printf("\nDespues de borrar el 38:\n");
    printf("Pre-orden: ");  preorden(raiz);  printf("\n");
    printf("In-orden : ");  inorden(raiz);   printf("\n");

    borranodo(3, &raiz);    /* tiene 1 hijo (el 5) */
    borranodo(50, &raiz);   /* es hoja */
    printf("Despues de borrar el 3 y el 50:\n");
    printf("In-orden : ");  inorden(raiz);   printf("\n");

    liberar(raiz);
    return 0;
}

nodo *nuevo(void)
{
    nodo *a = (nodo *)malloc(sizeof(nodo));
    if (a == NULL)
    {
        printf("Sin memoria\n");
        exit(1);
    }
    return a;
}

/* Insercion del profe. Si x no esta, lo crea donde corresponde;
   si ya esta, incrementa el contador. */
void consarbol(int x, nodo **y)
{
    nodo *a;
    a = *y;
    if (a == NULL)                       /* llegue a un lugar vacio: lo inserto aca */
    {
        a = nuevo();
        a->info = x;
        a->cont = 1;
        a->izq = a->der = NULL;
    }
    else if (x < a->info)
        consarbol(x, &a->izq);           /* menor -> por la izquierda */
    else if (x > a->info)
        consarbol(x, &a->der);           /* mayor -> por la derecha */
    else
        a->cont++;                       /* igual -> ya existia */
    *y = a;
}

nodo *buscar(nodo *a, int x)
{
    if (a == NULL)
        return NULL;                     /* no esta */
    if (x == a->info)
        return a;
    if (x < a->info)
        return buscar(a->izq, x);
    return buscar(a->der, x);
}

void preorden(nodo *a)   /* Raiz, Izq, Der */
{
    if (a)
    {
        printf("%d ", a->info);
        preorden(a->izq);
        preorden(a->der);
    }
}

void inorden(nodo *a)    /* Izq, Raiz, Der -> sale ORDENADO */
{
    if (a)
    {
        inorden(a->izq);
        printf("%d ", a->info);
        inorden(a->der);
    }
}

void posorden(nodo *a)   /* Izq, Der, Raiz */
{
    if (a)
    {
        posorden(a->izq);
        posorden(a->der);
        printf("%d ", a->info);
    }
}

int altura(nodo *a)
{
    int hi, hd;
    if (a == NULL)
        return 0;
    hi = altura(a->izq);
    hd = altura(a->der);
    return 1 + (hi > hd ? hi : hd);
}

/* Busca el MAYOR del subarbol que le pasan (el de mas a la derecha).
   Copia sus datos en el nodo a borrar (*y), lo "desengancha", y deja en *y
   la direccion del nodo que hay que liberar. Igual que el del PDF. */
void sustituir(nodo **x, nodo **y)
{
    if ((*x)->der != NULL)
        sustituir(&(*x)->der, y);       /* sigo bajando a la derecha */
    else
    {
        (*y)->info = (*x)->info;        /* copio el valor al nodo que se borra */
        (*y)->cont = (*x)->cont;
        *y = *x;                        /* ahora aux apunta al que voy a liberar */
        *x = (*x)->izq;                 /* su hijo izquierdo (si tiene) ocupa su lugar */
    }
}

void borranodo(int y, nodo **x)
{
    nodo *aux;

    if (*x == NULL)
        return;                          /* no estaba */

    if (y < (*x)->info)
        borranodo(y, &(*x)->izq);
    else if (y > (*x)->info)
        borranodo(y, &(*x)->der);
    else                                 /* lo encontre */
    {
        aux = *x;
        if ((*x)->izq == NULL)           /* casos hoja o 1 hijo: */
            *x = (*x)->der;              /*   el padre pasa a apuntar al otro hijo */
        else if ((*x)->der == NULL)
            *x = (*x)->izq;
        else                             /* 2 hijos: mayor de las menores */
            sustituir(&(*x)->izq, &aux);
        free(aux);
    }
}

/* pos-orden: primero libero los hijos, despues el padre */
void liberar(nodo *a)
{
    if (a)
    {
        liberar(a->izq);
        liberar(a->der);
        free(a);
    }
}
