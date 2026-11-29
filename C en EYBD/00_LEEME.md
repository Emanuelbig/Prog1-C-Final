# C en EyBD: biblioteca de estudio

Todo lo de C que se vio en **Estructura y Base de Datos** (1er cuatrimestre 2026, prof. Jonathan Pécora), ordenado por tema, con teoría en palabras simples, ejemplos que compilan y tus propios errores.

Sale de leer tus carpetas `clase 1` a `clase 5`, `colas`, `1er Parcial`, `Repaso programacion` y los PDF del profe (cadenas y recursividad, memoria dinámica, archivos, Morse, Ejercicio_01 y 02, AeroSky y árboles ABB).

## Orden de estudio
Cada tema se apoya en el anterior. En cada carpeta: **primero `teoria.md`, después los `.c`** (leelos, compilalos, cambiales cosas y mirá qué pasa).

| # | Carpeta | Qué hay | Clase de EyBD |
|---|---|---|---|
| 01 | `01_cadenas/` | `'\0'`, fgets/scanf, LargoCad, Mayu, inverso, vocales | clase 1-2 |
| 02 | `02_recursividad/` | caso base, pila de llamadas, factorial, fibonacci, arreglos | clase 2 |
| 03 | `03_memoria_dinamica/` | stack vs heap, malloc/calloc/realloc/free | clase 3 |
| 04 | `04_archivos_texto/` | FILE*, modos, putc/getc, fgets/fputs, fprintf | clase 3-4 |
| 05 | `05_archivos_binarios/` | fwrite/fread, lectura adelantada, fseek/ftell, modificar | clase 4 |
| 06 | `06_colas_pilas_arboles/` | nodos, cola, pila, ABB (recorridos y borrado) | colas + 2º cuatri |
| 07 | `07_ejercicios_tipo_parcial/` | amplitud térmica, gestión de ventas, Morse, AeroSky | clase 5 + parcial |
| 08 | `08_errores_que_ya_cometiste.md` | 33 errores reales de tus .c con la corrección | — |
| 09 | `09_machete.md` | todo en 2 páginas para repasar el día antes | — |

## Lo que te toca hacer a vos (sin resolver a propósito)
- `02_recursividad/practica_te_toca.md` → ejercicios 7 a 10 de la práctica (MCD, palíndromo, suma de dígitos, 1 al N).
- `07_ejercicios_tipo_parcial/aerosky_base.c` → la opción 4 (buscar reservas por pasajero).

Cuando los tengas, pasámelos y los revisamos.

## Cómo compilar
Desde PowerShell, parado en la carpeta del `.c`:
```powershell
gcc -Wall largo_cadena.c -o largo_cadena.exe
```
```powershell
.\largo_cadena.exe
```
Los programas que usan archivos crean el `.txt`/`.dat` en la carpeta desde donde los ejecutás (rutas relativas). `morse.c` necesita que `morse.txt` esté en esa misma carpeta.

Todos los `.c` de esta biblioteca se compilaron con tu gcc (MinGW 6.3) con `-Wall` sin advertencias.

## Diferencias con el estilo del profe (para que no te sorprendan)
Pécora escribe "a la vieja escuela": `#include <conio.h>`, `getch()`, `system("cls")`, `system("color 9f")`, `#define p printf`, `fflush(stdin)`, `gets`. Acá se dejó la **misma lógica y los mismos nombres** de funciones, pero:
- sin `conio.h` (no es estándar) → `getchar()` para pausar,
- `fgets` en lugar de `gets`,
- `while (getchar() != '\n');` en lugar de `fflush(stdin)`.

Si en el parcial te dan código del profe con esas cosas, ya sabés qué hace cada una (está explicado en cada `teoria.md`).

## Ojo con el TP final de Prog 1
Varios moldes de `05_archivos_binarios` (modificar con `fseek` + `fwrite`, pasar de binario a texto) son la base de los TODO de `tp final programacion 1/tarea.c`. Usalos para **entender** el molde; las 5 funciones del TP tienen otra firma y otras reglas (posición, baja lógica, `sonIguales`), así que escribilas vos.
