# 01 · Cadenas de caracteres (strings)

> Fuente: clase 1 y 2 de EyBD, PDF "Manejo de cadenas y recursividad" (Pécora).

## La idea en una línea
En C una cadena **no es un tipo propio**: es un arreglo de `char` que **termina con `'\0'`** (barra cero, el "carácter nulo").
El `'\0'` es como el punto final de una oración: sin él, `printf`, `strlen` o `strcpy` siguen leyendo memoria de más y pasan cosas raras.

```
char cad[10] = "Hola";

 índice:   0    1    2    3    4    5 ... 9
 valor :  'H'  'o'  'l'  'a'  '\0'  (basura)
```
- `char cad[81]` → entran **80 letras útiles + 1 lugar para el `'\0'`**.
- `strlen(cad)` devuelve 4 (no cuenta el `'\0'`). `sizeof(cad)` devuelve 10 (el tamaño de la caja entera).

## Dos formas de declarar
| Forma | Qué es | Se puede modificar? |
|---|---|---|
| `char cad[80] = "En un lugar";` | arreglo propio, 80 lugares | Sí |
| `char *cad = "En un lugar";` | puntero a un texto constante | **No** (si lo tocás, se puede colgar) |
| `char *cad = malloc(81);` | puntero a memoria pedida en el heap | Sí (y después `free`) |

⚠️ `char *name[80] = "..."` está **mal**: eso es un arreglo de 80 punteros, no una cadena. (Lo tenías en `clase 1/clase1.c` y `Repaso programacion/voladas.c`.)

## Dos formas de recorrer (lo que dice el PDF)
1. **Toda la cadena junta**: `printf("%s", cad)`, `strcpy`, `strcmp`… (funciones de `string.h`).
2. **Carácter por carácter**: un `for` que avanza hasta el `'\0'`.

```c
for (i = 0; cad[i] != '\0'; i++)   // o directamente: for (i = 0; cad[i]; i++)
    printf("-%c-", cad[i]);
```
`cad[i]` solo ya funciona como condición porque `'\0'` vale 0, y 0 es "falso".

## Leer una cadena desde el teclado
| Cómo | Lee espacios? | Seguro? | Comentario |
|---|---|---|---|
| `scanf("%s", cad)` | ❌ corta en el primer espacio | ❌ | "Juan Perez" → guarda "Juan" |
| `scanf("%[^\n]", cad)` | ✅ lee hasta el Enter | ⚠️ | Es lo que usa el profe. Con tope es mejor: `scanf(" %80[^\n]", cad)` |
| `gets(cad)` | ✅ | ❌❌ | **Eliminada del C moderno.** No controla el tamaño. No la uses. |
| `fgets(cad, sizeof(cad), stdin)` | ✅ | ✅ | La mejor. Pero **guarda el Enter** al final → hay que sacarlo |

El combo que tenés que saber de memoria:
```c
fgets(cad, sizeof(cad), stdin);
cad[strcspn(cad, "\n")] = '\0';   // busca el '\n' y lo cambia por '\0'
```
- `strcspn(cad, "\n")` = "¿en qué posición está el primer `\n`?". Si no hay, devuelve el largo (y pisa el `'\0'` con otro `'\0'`, no pasa nada).
- Si leés de un archivo hecho en Windows, usá `"\r\n"` (no `"\nr\n"` como quedó en tu `codigoMorse.c`).

⚠️ **`sizeof` con punteros**: si `cad` es `char *cad = malloc(81)`, entonces `sizeof(cad)` da 4 u 8 (lo que pesa el puntero), **no 81**. Con memoria dinámica pasale el número a mano: `fgets(cad, 81, stdin)`.
Y `sizeof(81)` es el tamaño de un `int` (4) → leés 3 letras. (Error de `clase 2/ejercicio 2 clase1.c`.)

## El problema del Enter "fantasma" (buffer del teclado)
Cuando hacés `scanf("%d", &n)` y apretás Enter, el número se lee pero **el `\n` queda esperando** en el buffer. El próximo `fgets` o `scanf("%[^\n]")` lo agarra y parece que "se saltea".

Soluciones:
```c
scanf("%d", &n);
while (getchar() != '\n');      // portable: "aspira" todo hasta el Enter (lo usaste en "Programa con base de datos.c")

fflush(stdin);                  // lo usa el profe. Anda en Windows/MinGW, pero NO es C estándar.

scanf(" %[^\n]", cad);          // el espacio antes del % saltea Enters y espacios viejos
scanf(" %c", &letra);           // ídem para leer un char
```

## Funciones de `string.h` que más se usan
| Función | Qué hace | Ojo |
|---|---|---|
| `strlen(s)` | largo sin el `'\0'` | devuelve `size_t`; para imprimir: `%d` con `(int)` o `%zu` |
| `strcpy(dest, orig)` | copia | `dest = orig` **no copia** cadenas, hay que usar strcpy |
| `strncpy(dest, orig, n)` | copia hasta n | puede no poner `'\0'` |
| `strcat(dest, orig)` / `strncat(dest, orig, n)` | pega al final | `dest` tiene que tener lugar |
| `strcmp(a, b)` | compara | **devuelve 0 si son iguales** (`if (strcmp(a,b) == 0)` o `if (!strcmp(a,b))`) |
| `strcspn(s, "\n")` | posición del primer carácter de la lista | el truco para sacar el Enter |
| `strchr(s, c)` | puntero a la primera aparición de `c` o NULL | |

De `ctype.h`: `tolower(c)`, `toupper(c)`, `isalpha(c)`, `isdigit(c)`, `isspace(c)`.

## Mayúsculas a mano (Ejercicio 03 del profe)
En la tabla ASCII, `'a'` = 97 y `'A'` = 65 → la diferencia es **32**.
```c
char mayor(char x) {
    return (x >= 'a' && x <= 'z') ? x - 32 : x;   // operador ternario = if corto
}
```
`condicion ? valor_si_verdadero : valor_si_falso`

## printf con ancho
- `%30s` → ocupa 30 lugares, texto alineado a la **derecha**.
- `%-30s` → 30 lugares, alineado a la **izquierda** (sirve para hacer tablas).
- `%-10d`, `%6.2f` → lo mismo con números (6 de ancho, 2 decimales).

## Archivos de esta carpeta
- `largo_cadena.c` → Ejercicio 01 y 02 (LargoCad, estática vs dinámica).
- `mayusculas_e_inverso.c` → Ejercicio 03 (Mayu) y 04 (Inverso iterativo).
- `vocales_consonantes.c` → Ejercicio 06 versión iterativa **y** recursiva.
