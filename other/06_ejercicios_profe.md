# Ejercicios tipo "hacé una función que…" (práctica para el oral)

Se practica en `tareaConComentariosyPruebas.c` (esta carpeta). **Nunca en `tarea.c`**, que es lo que se entrega.
Al ejecutarlo desde `other\`, crea su propio `productos.dat` acá: no toca los datos del TP.

**Regla:** él escribe el código; Claude explica, da el molde y revisa. Acá NO van soluciones (las que se le dieron el 1/12 están en el `.c` de práctica).

Datos de prueba (los de la consigna, cargar con opción 1):
101 Coca Cola 500 $1200 st40 · 102 Agua tonica $720 st15 · 103 Sprite $650 st8 · 104 Pomelo $580 st5

## Cómo reconocer el molde (antes de escribir)
| Si te pide… | Molde | Base / ya hecho |
|---|---|---|
| "¿cuántos…?", "¿cuánto suma…?", "¿cuál es el más…?" | recorrer todo (`while` + lectura adelantada, sin bandera) | listarProductos · E1, E3, E4 |
| "buscá el que…", "¿existe alguno…?" | buscar uno (bandera, corta al encontrar) | buscarCodigo · TODO 4 |
| "cambiale X a un producto" | leer, cambiar, escribir | darDeBaja · TODO 1, 2, E5 |
| "cambiale X a todos los que…" | `for` con contarRegistros + leer/escribirRegistro | E6 |
| "pasá a un .txt los que…" | exportar | TODO 3, E7 |

## Cómo agregar una opción nueva al menú (los 7 pasos)
| # | Qué | Dónde | Trampa |
|---|---|---|---|
| 1 | función de lógica | al final (o abajo de los TODO) | no imprime: devuelve |
| 2 | su prototipo | prototipos de archivo (él los agrupa con `//E1`, `//E3`…) | `;` al final |
| 3 | función de pantalla `opcion...` | al final | llama a la de lógica, guarda lo que devuelve e imprime |
| 4 | su prototipo | prototipos | olvidarlo da `implicit declaration of function` |
| 5 | constante en el `enum` | al final del enum | coma en la anterior |
| 6 | `printf` en `menu()` | antes de "Salir" | **cambiar el máximo de `pedirEnteroRango`** a la nueva |
| 7 | `case` en el switch del main | antes de `OPCION_SALIR` | llama a la de pantalla, con `break` |

## Lista (⭐ = más probable en el oral)
| # | Nivel | Función | Molde | Resultado esperado con los datos |
|---|---|---|---|---|
| E0 | 0 | Rutear `#include` para que compile desde `other\` | — | compila sin errores |
| E1 ⭐ | 1 | `long contarVigentes(FILE *arch)` + engancharla al menú | recorrer (listarProductos) + contador | 4; con 103 de baja → 3 |
| E2 | 1 | `long contarStockMenorA(FILE *arch, int limite)` | recorrer + contador + parámetro | límite 10 → 2 |
| E3 ⭐ | 2 | `float valorInventario(FILE *arch)`: suma precio × stock de los vigentes | recorrer + acumulador | 66900.00 |
| E4 ⭐ | 2 | `long posicionMasCaro(FILE *arch)` (NO_ENCONTRADO si no hay vigentes) | recorrer + máximo | 0 (Coca Cola) |
| E5 ⭐ | 2 | `int modificarDescripcion(FILE *arch, long posicion, const char *nueva)` | leer-cambiar-escribir (TODO 1) + `strcpy` | "Sprite" → "Sprite Zero" |
| E6 ⭐ | 3 | `long aumentarPrecios(FILE *arch, float porcentaje)`: solo vigentes, devuelve cuántos cambió | for con contarRegistros + leer/escribirRegistro | 10% → 1320, 792, 715, 638; devuelve 4 |
| E7 | 3 | `long exportarRangoPrecio(FILE *arch, const char *txt, float min, float max)` con encabezado | exportar (TODO 3) | [600, 800] → Agua tonica y Sprite |
| E8 | 3 | `generarCodigoUnico` con máximo de intentos (si el rango está lleno, hoy es un bucle infinito) | do-while + contador + `&&` | rango 1..4 con 101..104 → igual funciona; rango 101..104 → NO_ENCONTRADO |
| E9 | 3 | buscar por descripción **sin distinguir mayúsculas** o **parcial** (`strstr`) | TODO 4 | "pomelo" → pos 3 / "Cola" → pos 0 |
| E10 | 4 | ordenar el archivo por código (burbujeo con leerRegistro/escribirRegistro) | dos for + intercambio | queda ordenado de menor a mayor |

Después: **programa propio** parecido (otro tema, otro struct), armado desde cero.

## Estado (opciones del menú de práctica: 13 E1 · 14 E3 · 15 E4 · 16 E5 · 17 E6 · 18 E7 · 19 E8 · 20 E9 · 21 E10)
Nombres reales en su archivo: E4 `opcionMasCaro` + `mostrarOpcionMasCaro`, E5 `opcionDescripcionNueva`, E6 `aumentarPrecio` + `opcionAumentarPrecio`, E7 `exportarRangoPrecio`, E8 `generarCodigoSeguro`, E9 `buscarDescripcionSinMayusculas`, E10 `ordenarPorCodigo`.

| # | Estado | Notas |
|---|---|---|
| E0 | ✔ 1/12 | `#include "../tp final programacion 1/utiles.h"`, lo hizo solo |
| E1 | ✔ 1/12 | Función y opción 13 probadas: vacío → mensaje, 4 → 3 con 103 de baja. 1er intento: dejó los print, `fread` adentro del `if` y sin `leidos =` (bucle infinito), sin `return`; se le mostró la versión corregida. Al enganchar: olvidó el prototipo de `opcionContar` (lo resolvió leyendo el error). Agregó por su cuenta el caso `cantidad == 0`. Falta explicarla en voz alta |
| E2 | ⬜ | no se hizo (es E1 con un parámetro) |
| E3 | ✔ 1/12 | Opción 14 probada: vacío → mensaje, 66900.00, 61700.00 con 103 de baja. 1er intento: acumulador sin inicializar y sumaba solo precio; lo corrigió solo con pistas (usó variable auxiliar precio×stock: válido) |
| E4 | ✔ 1/12 | Probado: 4 → Coca, 101 de baja → Agua, todos de baja → mensaje. Arregló `posMasCaro = NO_ENCONTRADO`. Quedaron nombres `opcionMasCaro` (lógica) / `mostrarOpcionMasCaro` (pantalla): anda, pero contra la convención (las `opcion...` son de pantalla). |
| E5 | ✔ 1/12 | Probado sin warnings: 103 Sprite → Sprite Zero, se ve en el listado. Lógica OK con `strcpy` (1er intento: `=` con array). Pantalla con molde opcionPrecio (1er intento copió la del más caro). Bug: `printf` con dos `%s` y un argumento → segmentation fault con código existente (probado); él creyó que era por el código equivocado. Lección: leer los warnings |
| E6 | ✔ 1/12 | Pidió el código entero (se le dio). Probado en su archivo: 103 de baja + 10% → 3 actualizados, 1320/792/638, Sprite sin tocar. No contestó las 4 preguntas (for vs while, `<=`, división entera, por qué el de baja no cambia): hacerlas en el ensayo |
| E7–E10 | ✔ 1/12 | **Los escribió Claude** a pedido suyo (apuro por la mesa), en su archivo, opciones 18–21, con comentarios. Probados: E7 600–800 → Sprite y Agua tonica + títulos, 100–200 → solo títulos; E8 rango 101–104 lleno → mensaje, 101–105 → 105; E9 "pOmElO" y "COCA COLA 500" encontrados; E10 104,101,103,102,105 → ordenado. Él no los escribió: si hay tiempo, que los explique |
| E11 | ✔ 1/12 | `contarDadosDeBaja` (opción 22), él. Corrigió arrancar en -1 y devolver +1. **Falta**: en `opcionContarDeBaja` cambiar `== NO_ENCONTRADO` por `== 0` |
| E12 | ✔ 1/12 | `buscarSinStock` (opción 23), él. Errores: bandera renombrada a medias (`encontrado` sin inicializar en el while) y mostrar `prod` sin `leerRegistro`; los corrigió |
| E13–E27 | ✔ 1/12 | **Los escribió Claude** (opciones 24–38), uno o dos por molde, con comentarios de qué molde y qué cambia: A contarStockMenorA, stockTotal, precioPromedio, posicionMasBarato, codigoSiguiente · B existeDescripcion, buscarDescripcionParcial (strstr), buscarPrecioMenorA · C aplicarDescuento, modificarStock · C' reponerStock, darDeBajaSinStock · D exportarVigentes, exportarDadosDeBaja · binario hacerBackup. Probados con los datos de la consigna: 2, 68, 787.50, Pomelo, 105, Cola→0, 700→Sprite, 1080, reponer→2, vigentes.txt/bajas.txt/backup.dat (192 bytes) OK |

## Otras funciones posibles (lista del 1/12, sin resolver)
Cada una sale de un molde que ya hizo. Entre paréntesis: el ejercicio más parecido.
- **Recorrer todo:** contarDadosDeBaja (E1 con `!prod.activo`) · stockTotal (E3 sumando stock) · precioPromedio (E3 + E1, cuidado ÷0) · posicionMasBarato (E4 con `<`) · posicionMayorStock (E4) · listar en pantalla los de stock bajo o los dados de baja (listarProductos con otro if)
- **Buscar uno:** existeDescripcion → 1/0 (TODO 4) · buscar parcial con `strstr` (TODO 4) · primer producto sin stock (TODO 4 con `stock == 0`)
- **Leer-cambiar-escribir uno:** modificarStock directo (TODO 1) · bajaPorCodigo (buscarPorCodigo + darDeBaja) · modificar varios campos a la vez (TODO 1 + E5)
- **Recorrer y modificar todos:** darDeBajaSinStock (E6 con `stock == 0` → activo = 0) · descuento a los de stock bajo (E6 con otra condición)
- **Archivos:** exportar todos los vigentes a CSV con títulos (E7 sin rango) · exportar los dados de baja (TODO 3) · backup de vigentes a otro .dat (compactarArchivo sin remove/rename)
- **Variantes de sus TODO:** código consecutivo = mayor código + 1 (E4 sobre `codigo`, incluye los de baja) · TODO 4 que devuelva cuántas coincidencias (E1) · TODO 3 que también exporte el precio · TODO 2 que al reactivar ponga el stock en 0
