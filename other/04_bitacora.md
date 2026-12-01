# Bitácora y estado

## ▶ Retomar acá (1/12/2026, día de la mesa)
**La mesa es HOY, martes 1/12 a la noche** (hora sin confirmar: el profe no contestó si es a las 19). Formato del oral en `05_evaluacion_profe.md`.

Hecho:
- 30/11: repaso de tarea.c por bloques. Bloque 1 (include/define/enum/struct), 2 (prototipos y main) y 3 (abrirArchivo, leer/escribirRegistro, contarRegistros) explicados y corregidos. Bloque 4 (buscarCodigo) explicado, sin contestar.
- 1/12: práctica con código en `tareaConComentariosyPruebas.c`: E0–E5 los hizo él (con pistas y correcciones), E6 se le dio entero, E7–E10 los escribió Claude. Todo compila sin warnings y está probado (detalle en `06_ejercicios_profe.md`).
- 1/12: arrancó el repaso de los TODO para el oral: se le dio un machete de los 5 (frase 🎤 + preguntas probables) y se explicó `opcionPrecio` en 5 bloques con traza (101 → -5 → 1300).

Qué sigue (en este orden):
1. Que conteste las 5 preguntas de `opcionPrecio` (desarmar `buscarPorCodigo(arch, leerEntero(...))`, por qué lee el registro dos veces, `&nuevoPrecio`, por qué `prod.precio` sigue en 1200, qué pasa con el 103 de baja).
2. TODO 2 + `opcionReactivar`, después TODO 3, 4 y 5 con sus opciones.
3. Simulacro de oral: 10 preguntas mezcladas, de a una.
4. Si sobra tiempo: escribir sin mirar `posicionMasBarato`, `darDeBajaSinStock` y código consecutivo (mayor + 1).

Puntos flojos (reforzar):
- `&prod` vs `prod`: confundió dirección con contenido ("sobreescribir la dirección"). Regla que se le dio: fread/fwrite siempre piden una dirección; si la variable ya es dirección va sin `&`, si es la ficha va con `&`.
- Cuentas de posiciones: dijo 48 × 6 para la posición 5; hizo contarRegistros al revés (48 ÷ 240). No sabía que contarRegistros cuenta los dados de baja.
- Errores de apuro: `=` al revés (`prod.precio = precioMasCaro`), función de pantalla que se llama a sí misma (igual que en el TODO 5), `printf` con más `%` que datos (segmentation fault), olvidar un prototipo.
- Elegir el molde: en el E4 usó "buscar con bandera" para un máximo. Tabla de "cómo reconocer el molde" en `06_ejercicios_profe.md`.
- Contesta el "qué" pero le falta el "por qué": en el oral, pedirle siempre las dos cosas.

## Estado de los TODO
| # | Función | Estado | Notas |
|---|---|---|---|
| 1 | modificarPrecio | ✔ hecha y probada | Caso de la consigna OK ($1200.00 -> $1300.00) |
| 2 | reactivarProducto | ✔ hecha y probada | Caso de la consigna OK, también el mensaje al repetir |
| 3 | exportarStockBajo | ✔ hecha y probada | Probado: consigna, exportar dos veces, 103 de baja, error al crear el txt. Comentarios limpios (1/12). Se le mostró la función completa después de tres intentos: **reforzarla en el oral** |
| 4 | buscarPorDescripcion | ✔ hecha y probada (25/11) | Probado: "Pomelo" → pos 3; "pomelo", "Fanta" y Pomelo de baja → no encontrado. Copió bien el recorrido de `buscarCodigo` (dejó nombres del molde y `return encontrado`: válido). Trabó en el `if` (quedó `prod.codigo == && codigo`, `=` por `==`). Pidió la solución al 1er intento y se le mostró: **reforzar en el oral** (sonIguales vs `==`, para qué la bandera en el while). Ya pegada y probada. Usa `(char *)descripcionBuscada` para que `sonIguales` no avise por el `const` (pregunta probable) |
| 5 | generarCodigoUnico | ✔ hecha y probada (29/11) | Prueba: códigos 1,2,5 vigentes y 3 de baja, rango 1..5 → 200/200 devolvió 4. Opción 12 OK. Errores en el camino: pedía min/max con printf, copió el prototipo en vez de llamar, llamó a generarCodigoUnico dentro de sí misma (recursión infinita), en la 2b cambió NO_ENCONTRADO en vez de ACTIVO. Comentarios y líneas `(void)` ya borrados (1/12). **Reforzar en el oral:** por qué do-while, qué devuelve buscarCodigo, por qué `||` |

Leyenda: ⬜ sin empezar · 🟡 en curso · ✔ hecha y probada · 🎤 sabe explicarla

## Pendientes
- **Comentarios de tarea.c: resuelto (1/12).** Ya no quedan los comentarios de apuntes en leerRegistro/darDeBaja ni las líneas `(void)`. tarea.c compila sin errores ni warnings con `-Wall -Wextra`.
- Include: `#include "utiles.h"` (misma carpeta). **Preguntarle al profe en la mesa si lo acepta así o con la ruta original `../../../utiles.h`.** En el archivo de práctica (`other`) es `#include "../tp final programacion 1/utiles.h"` (E0).
- VS Code: si abre el `.c` suelto (sin carpeta) marca ~57 errores falsos (IntelliSense no encuentra el compilador). Solución: File → Open Folder → `Prog1-C-Final`. gcc compila igual.
- Git: no hay `.gitignore`. Están commiteados `build/`, `*.o`, `*.exe` y `productos.dat` (en `tp final programacion 1` y en `other`). Conviene un `.gitignore` con `build/`, `output/`, `*.exe`, `*.o`, `*.dat`, `*.tmp`, `stock.txt`, `precios.txt` (después de la mesa).
- `productos.dat` del TP (5 registros, stock mínimo 20): con la opción 10 exporta 0 productos y **está bien**. Para ver resultados, cargar los datos de `01_consigna.md`.

## Plan viejo (del 25/11, ya pasado: la mesa quedó el martes 1/12)
Él dijo (25/11) que se asiste mucho con IA y no retiene las funciones. Plan: no estudiar "C entero", solo lo que está en su tarea.c.
- Jue 26: TODO 5 (él solo, con molde) + limpiar comentarios.
- Vie 27: entender las 7 funciones base, una por una, con "explicámelo vos".
- Sáb 28: ensayo oral 1 (yo de profe, preguntas de la lista).
- Dom 29: ensayo oral 2 + cambios en vivo ("¿y si buscara por stock?") + repaso de lo que falló.
- Lun 30: repaso corto de la lista de preguntas, nada nuevo.
Concepto aclarado 25/11: `&` = paso la dirección para que la función cambie MI variable; no se "devuelve" (el cambio queda hecho); la declaración es `int f(int *p)`, la llamada `f(&x)`.

## Fichas en papel (pedido suyo 25/11: "explicame todas las funciones así, paso por paso, y yo anoto")
Formato que le gustó: ejemplo chico (`duplicar` + main), qué va en la declaración vs. en la llamada, dibujo de memoria. Una ficha por vez, corta, para copiar a mano.
26/11: pidió frenar el TODO 5 (ya se le dio la explicación: do-while, `||`, buscarCodigo con ACTIVO y DADO_DE_BAJA) y ver **la arquitectura del programa en bloques chicos** primero. Bloques: A arquitectura (2 capas: pantalla/opciones vs. archivo; main = menú en do-while + switch) ✔ · B include/define/enum ✔ · C prototipos · D main · E una opción completa (opcionPrecio → TODO 1) · después volver al TODO 5.
Orden fichas: 0 punteros/& ✔ · Ficha 2 leer/escribirRegistro ✔ (entendió `fread(prod)` sin & porque ya es dirección) (corregido: `char *m` no `*char m`; `&` solo si la función tiene que cambiar mi variable; arrays/textos van SIN `&`) · 1 struct + archivo como vector + abrirArchivo ✔ · 2 leer/escribirRegistro (fseek, fread, fwrite) · 3 buscarCodigo (lectura adelantada + bandera) · 4 darDeBaja/actualizarStock · 5 compactar · 6–10 sus TODO 1–5 · 11 TODO 5 cuando esté.

## Cómo le sirve aprender
- El 25/11 dijo que C se le hace muy cuesta arriba. Le funciona: partir de una función que ya existe, un cambio por vez, tablas y ejemplos con los datos de la consigna.
- Los blancos sueltos (`____`) lo trabaron. Mejor: molde + tabla de qué cambiar.
- Los errores que tuvo: `=!` por `!=`, `Product` por `Producto`, llamar a `abrirArchivo` sin guardar lo que devuelve, no saber armar la segunda condición del `if`, dudas con tipo y nombre (`size_t leidos`).
- 1/12: le funcionó "molde + tabla de ① queda / ② cambia / ③ se va" sobre una función que ya existe (contarVigentes desde listarProductos, opcionContar desde opcionExportar, opcionDescripcionNueva desde opcionPrecio). Cuando escribe solo, compila y ve el error del gcc, lo resuelve leyendo el mensaje (prototipo faltante). Pide "tirame el código" cuando está apurado.
- Manual hecho a pedido suyo: `Manual de C - TP archivos binarios.docx` (esta carpeta, Word editable, 5 páginas). Los **cuatro moldes** (A recorrer, B buscar, C modificar, D exportar) están en las págs. 2 y 3: usar esos nombres al explicar.

## Preguntas probables del oral (ir sumando; respuestas cortas en el manual, sección 9)
- ¿Por qué baja lógica y no física?
- ¿Por qué hay que hacer fseek antes de escribir, si ya leí ese registro? (dos razones: el fread dejó el cursor en el registro siguiente, y en modo `rb+`/`wb+` C exige reposicionarse entre leer y escribir)
- ¿Qué es la lectura adelantada y por qué no usar feof?
- ¿Por qué `int activo` y no `bool`? (lo preguntó él 19/11: ambos sirven; con bool el struct sigue en 48 bytes por el relleno; en el ABM el profe usa bool. En tarea.c no se cambia)
- ¿Por qué `&prod` al leer y `prod` al escribir?
- ¿Por qué `rewind` en exportar y no en compactar?
- ¿Qué diferencia hay entre devolver 0 y -1 al exportar?
- ¿Por qué no usar `abrirArchivo` para el txt? (lo intentó él: `rb+` no vacía el archivo y abre en binario)

- ¿Por qué `(char *)` en el TODO 4? (cast: sonIguales pide `char *` y el parámetro es `const char *`)
- ¿Qué pasa en el TODO 5 si el rango está lleno? (bucle infinito → E8 con límite de intentos)
- ¿Por qué `opcionPrecio` lee el registro si `modificarPrecio` también lo lee? (para mostrar el precio actual y guardar el viejo para el mensaje; capas separadas)
- ¿Por qué el `#define` no lleva `;`? ¿Es una variable global? (reemplazo de texto antes de compilar, sin memoria)
- ¿Qué pasa si falta un `break` en el switch? (sigue al case de abajo: baja → compactar)

Se le dejaron tres sin responder (TODO 3), para arrancar el ensayo: ¿qué pasa si sacás `exportados = 0` y exportás 2?, ¿si movés el segundo `fread` adentro del `if`?, ¿si cambiás `"w"` por `"a"` y exportás dos veces?

## Sesiones
- 19/11/2026: se leyó todo el material y se armó este cerebro. Siguiente: Emanuel lee pptx Binarios y arrancamos TODO 1.
- 23/11/2026: notas movidas de `Programacion 1\_cerebro_final_prog1` a `FINAL PROG 1 2026 DICIEMBRE\other`.
- 23/11/2026 (tarde): include resuelto. Clase 0: archivo como vector de structs + leerRegistro/escribirRegistro + darDeBaja. Siguiente: él escribe TODO 1.
- 25/11/2026: TODO 1 y 2 ya escritos (v2 y v3 del repo). TODO 3 escrito y probado. Manual de C en Word. Siguiente: TODO 4, en la compu de su casa.
- 28/11/2026: preguntó cómo abrir con doble clic. Se le explicó `gcc ... -o tarea.exe` dentro de `tp final programacion 1` (el .exe solo depende de DLLs de Windows; con doble clic usa el productos.dat de esa carpeta; recompilar después de cada cambio). Opcional: `compilar.bat` que crea él. Agregar `*.exe` al `.gitignore`.
- 25/11/2026 (noche, otra compu): se releyó el proyecto (repo en v4). Compila sin warnings. Prueba automática con los datos de la consigna: op 8, 9 (y repetir), 10 y `stock.txt` dan exactamente lo esperado. Se encontraron comentarios fuera de los TODO (ver Pendientes). Aclaraciones dadas: el `&` con analogía de la fotocopia; con fseek sí se podría escribir solo un campo (se reescribe entero por simple y porque la consigna pide reusar leer/escribirRegistro).
- 28/11/2026 (2): preguntó `cad[strcspn(cad,"\n")]=0` y `scanf(" %80[^\n]",cad)`. Se comparó con `leerCadena` de utiles.h (fgets + saca el \n + limpia el buffer si sobró texto). Posible pregunta oral: ¿por qué fgets y no scanf %s? (scanf %s corta en el espacio; fgets controla el tamaño).
- 29/11/2026: TODO 5 terminado y probado. Pidió volver a ver los 5 TODO de forma visual: se hizo `Guía visual - TODO 1 a 5.docx` (esta carpeta, 24 págs.): mapa de llamadas, archivo como cajones, tabla de herramientas (declaración vs. llamada), un capítulo por TODO (ficha, diagrama, código, línea por línea, seguimiento con datos de la consigna, errores que tuvo) y 22 preguntas del oral con respuestas al final (P1–P22). Usar esa numeración en el ensayo.
- 30/11/2026 (2): preguntó para qué sirve el pptx de Texto si "no hay persistencia en texto". Se le aclaró que el TODO 3 sí escribe un .txt (stock.txt es un reporte, no persistencia). Diapos útiles: 4, 5, 7, 9, 19, 21 y 22. Se pueden saltear 10–18 y 20 (fgetc/fputs/fscanf no se usan).
- 29/11/2026 (2): él editó la guía (pegó leerRegistro/escribirRegistro en TODO 1 y 2 y la versión del TODO 3 con contarRegistros). Se rearmó prolija (37 págs.): tabla «quién llama a quién», capítulo del main/enum/abrirArchivo, sección «Cómo se conecta» en cada TODO con el código real de la opción que lo llama y de cada función que usa, «otra forma» del TODO 3, capítulo de utiles.h. Ahora son 24 preguntas (P4 = por qué `fread(...) == 1`; P15 = TODO 3 de otra forma), así que la numeración P5 en adelante cambió. Su versión editada quedó como «(tu versión anterior).docx».
- 30/11/2026 (3): el profe contestó cómo es el oral (guardado en `05_evaluacion_profe.md`). Repaso por bloques de tarea.c: Bloques 1–3 explicados y corregidos (sus respuestas: bien el enum, el `== 1` y "modularizar"; mal la posición 5 en bytes, contarRegistros al revés, `&prod`). Bloque 4 (buscarCodigo) explicado.
- 1/12/2026: pidió pasar al código. Ejercicios en `tareaConComentariosyPruebas.c` (lista en `06_ejercicios_profe.md`): E0 rutear el include ✔, E1 contarVigentes ✔, E3 valorInventario ✔, E4 posicionMasCaro ✔, E5 modificarDescripcion ✔ (él, con correcciones), E6 aumentarPrecio ✔ (código dado), E7–E10 escritos por Claude (opciones 18–21, probados). Se le dio la lista de otras funciones posibles y de qué función del base sale cada molde. Arrancó el repaso de los TODO: machete de los 5 + `opcionPrecio` en detalle.
- 1/12/2026 (2): ensayo oral de los 5 TODO. Flojo siempre en lo mismo: leer `!= NO_ENCONTRADO` como "no está" (es "lo encontró"), no seguir el if/else if desde la primera línea de la opción, no dar el ejemplo con números. Bien: TODO 1 y 2, ideas generales. Escribió E11 y E12 solo. Se le armó el abanico de funciones por molde y Claude escribió E13–E27 (opciones 24–38) en el archivo de práctica, probados.
