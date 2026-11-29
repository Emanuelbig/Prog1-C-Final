# 09 · Machete de C (todo EyBD en 2 páginas)

## Includes
```c
#include <stdio.h>    // printf, scanf, fgets, FILE, fopen, fread, fwrite...
#include <stdlib.h>   // malloc, calloc, realloc, free, exit, system
#include <string.h>   // strlen, strcpy, strcmp, strcat, strcspn
#include <ctype.h>    // tolower, toupper, isalpha, isdigit
#include <stdbool.h>  // bool, true, false
```

## Formatos
| `%d` int | `%f` float (`%.2f` 2 decimales) | `%c` char | `%s` cadena | `%ld` long | `%-10s` 10 lugares a la izq. | `%6.2f` ancho 6 |

## Cadenas
```c
char cad[81];                                   // 80 letras + '\0'
fgets(cad, sizeof(cad), stdin);                 // leer con espacios
cad[strcspn(cad, "\n")] = '\0';                 // sacar el Enter
scanf(" %80[^\n]", cad);                        // alternativa del profe
for (i = 0; cad[i]; i++) ...                    // recorrer hasta '\0'
strcmp(a, b) == 0                               // son iguales
strcpy(dest, orig);                             // copiar (NO dest = orig)
while (getchar() != '\n');                      // limpiar el Enter que dejó scanf
```

## Recursividad
```c
tipo f(params) {
    if (CASO_BASE) return VALOR_CONOCIDO;
    return ALGO combinado con f(PROBLEMA_MAS_CHICO);
}
// arreglo:  if (n == 0) return 0;  return v[n-1] + f(v, n-1);
// cadena:   if (x[pos] == '\0') return;  ...; f(x, pos+1);
// antes de la llamada = a la ida (en orden) | después = a la vuelta (al revés)
```

## Memoria dinámica
```c
T *p = (T*) malloc(n * sizeof(T));      // calloc(n, sizeof(T)) = igual pero en 0
if (p == NULL) { printf("Sin memoria"); return 1; }
p[i] ...                                // como un arreglo
temp = (T*) realloc(p, nuevo * sizeof(T)); if (temp) p = temp;
free(p); p = NULL;
```

## Archivos: modos
| | texto | binario | si no existe | si existe |
|---|---|---|---|---|
| leer | `"r"` | `"rb"` | NULL | lee |
| escribir de cero | `"w"` | `"wb"` | crea | **borra** |
| agregar | `"a"` | `"ab"` | crea | agrega al final |
| leer y modificar | `"r+"` | `"rb+"` | NULL | modifica ✅ |
| crear y leer | `"w+"` | `"wb+"` | crea | borra |

## Archivos: molde
```c
FILE *f = fopen("x.dat", "rb");
if (f == NULL) { printf("Error"); return 1; }
...
fclose(f);
```

## Texto
```c
putc(ch, f);          ch = getc(f);           // hasta EOF (ch es int)
fputs(cad, f);        fgets(cad, tam, f);     // hasta NULL
fprintf(f, "%d\n", x);                         // archivo PRIMERO
while (fgets(renglon, sizeof(renglon), f) != NULL) { ... }
```

## Binario
```c
fwrite(&r, sizeof(r), 1, f);                 // 1 struct
fwrite(vec, sizeof(T), cant, f);             // arreglo entero
fread(&r, sizeof(r), 1, f);                  // devuelve cuántos leyó

// LECTURA ADELANTADA
fread(&r, sizeof(r), 1, f);
while (!feof(f)) {
    ...procesar r...
    fread(&r, sizeof(r), 1, f);
}

rewind(f);                                    // al principio
fseek(f, 0L, SEEK_END);                       // al final (para agregar)
fseek(f, n * sizeof(T), SEEK_SET);            // al registro n (desde 0)
fseek(f, -(long)sizeof(T), SEEK_CUR);         // 1 registro para atrás
cant = ftell(f) / sizeof(T);                  // (después de ir al final) contar registros

// MODIFICAR ("rb+"): buscar -> cambiar en RAM -> fseek atrás -> fwrite
```

## Structs
```c
typedef struct { int cod; char nom[30]; float precio; } registro;
registro r;      r.cod = 1;            strcpy(r.nom, "Ana");
registro *p;     p->cod = 1;           // flecha con punteros
```

## Nodos (cola / pila / ABB)
```c
typedef struct elemento { int dato; struct elemento *sig; } nodo;
nodo *x = (nodo*) malloc(sizeof(nodo)); x->dato = 5; x->sig = NULL;

// COLA (FIFO): acolar por q (final), desacolar por p (frente)
if (*p == NULL) *p = nuevo; else (*q)->sig = nuevo;   *q = nuevo;
aux = *p; *p = (*p)->sig; free(aux);

// PILA (LIFO): nuevo->sig = *tope; *tope = nuevo;

// ABB: izq < raíz < der
// Pre RID | In IRD (sale ordenado) | Pos IDR
// borrar con 2 hijos: mayor de las menores o menor de las mayores
```

## Compilar y ejecutar (PowerShell, en la carpeta del .c)
```
gcc -Wall archivo.c -o archivo.exe
.\archivo.exe
```
`-Wall` muestra todas las advertencias: leelas, muchas veces son el error.
