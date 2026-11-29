# 03 · Memoria dinámica

> Fuente: clase 3 de EyBD, PDF "Asignación dinámica de memoria" (Pécora).

## El problema que resuelve
Con `int edades[50];` el tamaño queda fijo **cuando se compila**. ¿Y si el usuario quiere cargar 3? Desperdiciás 47. ¿Y si quiere 80? No entran.
La memoria dinámica te deja **pedir la memoria mientras el programa corre**, justo la cantidad que hace falta.

Analogía: el stack es tu mochila (chica, se vacía sola cuando terminás); el heap es un depósito donde **alquilás** lugar. Lo alquilás con `malloc` y lo **tenés que devolver** con `free`. Si no lo devolvés, queda ocupado aunque ya no lo uses (**fuga de memoria / memory leak**).

## Mapa de memoria de un programa
```
 ┌───────────────────────┐  direcciones altas
 │ Args / entorno        │
 ├───────────────────────┤
 │ STACK (pila)          │  variables locales y llamadas a funciones. Crece hacia abajo ↓
 │          ↓            │
 │                       │
 │          ↑            │
 │ HEAP                  │  memoria dinámica (malloc/calloc). Crece hacia arriba ↑
 ├───────────────────────┤
 │ BSS / Datos           │  variables globales y static
 ├───────────────────────┤
 │ Texto (código)        │  las instrucciones del programa. Solo lectura
 └───────────────────────┘  direcciones bajas
```
(El PDF menciona también los registros SP = Stack Pointer, SS = Stack Segment, DS = Data Segment; con saber qué apunta a qué alcanza.)

## Stack vs Heap (tabla del profe)
| | Stack | Heap |
|---|---|---|
| Tamaño | Fijo | Variable |
| Gestión | Automática | **Manual** (vos hacés `free`) |
| Se decide en | Compilación | Ejecución |
| Velocidad | Rápida | Más lenta |

## Variables locales: alcance y ciclo de vida
- **Alcance (scope)**: solo se ven dentro de las `{}` donde se declararon.
- **Ciclo de vida**: nacen al entrar a la función y mueren al salir. No guardan valor entre llamadas.
- Un puntero también es una variable local. Lo que vive en el heap **no** muere al salir de la función: muere con `free`.

## Las 4 funciones (todas en `<stdlib.h>`)
| Función | Para qué | Ejemplo |
|---|---|---|
| `malloc(bytes)` | reserva un bloque. **Viene con basura** | `p = (int*) malloc(n * sizeof(int));` |
| `calloc(n, tam)` | reserva n elementos **inicializados en 0** | `p = (int*) calloc(n, sizeof(int));` |
| `realloc(p, bytes)` | agranda/achica un bloque. **Puede moverlo** de dirección | `p = realloc(p, nuevo * sizeof(int));` |
| `free(p)` | devuelve el bloque | `free(p); p = NULL;` |

## ¿Por qué `malloc` devuelve `void*`?
Porque `malloc` no sabe qué vas a guardar: te da un puntero "genérico". Con el **cast** `(int*)` le decís al compilador cómo interpretar esa dirección. En C el cast es opcional (el profe lo pone siempre; ponelo vos también, no molesta).

`malloc` solo te devuelve la **dirección del primer byte**. El tamaño del bloque **no se guarda** en el puntero → vos tenés que acordarte de `n`.

## El molde de 5 pasos (de memoria)
```c
int *v;                                   // 1. puntero del tipo que quiero guardar
v = (int*) malloc(n * sizeof(int));       // 2. pido n lugares del tamaño de un int
if (v == NULL) {                          // 3. VALIDO: si no hay memoria, devuelve NULL
    printf("No hay memoria\n");
    return 1;
}
for (i = 0; i < n; i++) v[i] = ...;       // 4. lo uso como un arreglo normal: v[i] o *(v+i)
free(v);                                  // 5. lo devuelvo
v = NULL;                                 //    y evito el "puntero colgante"
```
`sizeof(int)` hace que funcione en cualquier máquina (un int no pesa lo mismo en todas).

## Con structs (lo que más vas a usar)
```c
Jugador *equipo = (Jugador*) malloc(cantidad * sizeof(Jugador));
equipo[i].puntaje = 10;          // con [i] se usa punto
(equipo + i)->puntaje = 10;      // es lo mismo con flecha
```

## realloc: la cadena que crece (ejemplo del PDF)
Se arranca con capacidad 10 y cuando se llena se **duplica**. Duplicar es mejor que sumar de a 1 porque hacés menos realloc.

⚠️ **Precaución del PDF**: si `realloc` falla devuelve NULL, y si hiciste `p = realloc(p, ...)` **perdiste** la dirección vieja (y no la podés liberar). Lo correcto:
```c
char *temp = (char*) realloc(cadena, capacidad * sizeof(char));
if (temp == NULL) {
    free(cadena);        // libero lo que ya tenía
    return 1;
}
cadena = temp;
```

## Errores clásicos
- No validar `NULL` después de `malloc`.
- Olvidarse el `free` → fuga.
- Usar el puntero después del `free` → puntero colgante (por eso `p = NULL`).
- `free` dos veces del mismo puntero → se cuelga.
- `sizeof(p)` de un puntero da 4/8, no el tamaño del bloque.
- Olvidarse el `'\0'` al armar una cadena a mano.

## Archivos de esta carpeta
- `malloc_enteros.c` → el ejemplo del PDF (n enteros) + la misma con `calloc`.
- `cadena_que_crece.c` → ejemplo completo con `realloc` (versión corregida de tu `clase 3/clase3.c`).
- `arreglo_structs.c` → arreglo dinámico de structs (tu torneo de videojuegos).
