# 07 · Ejercicios tipo parcial de EyBD (resumen de enunciados)

Los enunciados originales están en `Estructura y Base de Datos/` (los PDF de Pécora). Acá están resumidos y con lo que **mezcla** cada uno, para que sepas qué repasar.

| Ejercicio | Temas que mezcla | Archivo |
|---|---|---|
| 1. Amplitud térmica | binario `wb+`, código único, validación, lectura adelantada, máximo | `amplitud_termica.c` ✅ |
| 2. Gestión de ventas | 2 binarios, vectores → archivo, búsqueda, modificar con `rb+` | `gestion_ventas.c` ✅ |
| 3. Decodificador Morse | texto línea a línea, struct-tabla, `strcmp`, `strncat` | `morse.c` + `morse.txt` ✅ |
| 4. AeroSky | matriz de structs, menú, validación | `aerosky_base.c` (opción 4: **te toca**) |
| 5. Biblioteca Nacional | memoria dinámica + binario + recursión + binario→texto | lo hiciste vos (`1er Parcial/bibliotecaEjRepaso.c`), ver bugs en `08_errores_que_ya_cometiste.md` |
| 6. Kiosco | memoria dinámica + texto con `fprintf` + recursión | lo hiciste vos (`ejercicioKioscoInventado.c`) ✅ anda |
| 7. Torneo de videojuegos | memoria dinámica + binario `ab` + lectura adelantada | lo hiciste vos (`ejercicioInventado.c`) ✅ anda |

---

## 1. Sistema de registros de temperatura por ciudad (Ejercicio_01)
- Cargar ciudades: código, nombre, temperatura mínima y máxima. **Fin de carga: código 0.**
- **No permitir códigos repetidos.**
- **Controlar que la máxima sea mayor a la mínima.**
- Mostrar tabla: COD, CIUDAD, MÍNIMA, MÁXIMA, AMPLITUD (= máx − mín).
- Mostrar cuál es la **amplitud máxima** y a qué ciudad corresponde.
- Struct obligatorio:
```c
typedef struct { int cod_ciu; char nom_ciu[30]; float t_min; float t_max; float dif_t; } registro;
```
Clave: el archivo se abre con `"wb+"` una sola vez; para buscar duplicados se hace `rewind` y se recorre; para agregar `fseek(x, 0L, SEEK_END)`. La amplitud máxima se busca en una pasada y en otra se imprimen las ciudades que la tienen.

## 2. Sistema para gestión de ventas (Ejercicio_02)
- Clientes (`regcli`: código, nombre, cuenta) y artículos (`regarti`: código, nombre, precio, stock, facturación) en **dos archivos binarios**.
- Al inicio, una función carga los archivos desde **vectores predefinidos** (están en el enunciado).
- Mostrar clientes y artículos.
- Ingreso de ventas por **número de factura (0 = fin)**: elegir cliente por código y los artículos; **verificar stock**; si hay, bajar stock, sumar facturación del artículo y sumar a la cuenta del cliente.

Clave: `rb+` para modificar; buscar devolviendo la posición y pisar con `fseek(pos * sizeof, SEEK_SET)` + `fwrite`.
(Tu `pruebaDel2GestionDeVentaIA.c` también está bien resuelto, pero con otros nombres de struct; el profe va a esperar `regarti`/`regcli`.)

## 3. Decodificador de mensajes en código Morse
1. Abrir `morse.txt` (ruta modificable): un código por línea; **línea vacía = espacio entre palabras**.
2. Mostrar el contenido original tal cual.
3. Decodificar cada línea con una tabla `Traduccion` (A–Z y 0–9) y una función `ConvierteMorse`.
4. Armar el mensaje completo con `strncat`.
5. Mostrarlo. 6. Cerrar el archivo.
Pide funciones auxiliares `mostrar`, `error` y `pausa`. Salida de ejemplo: `HELLO WORLD`.

## 4. AeroSky Airlines (reservas de asientos)
Matriz `Asiento avion[25][4]`; cada asiento: fila (1–25), columna ('A'–'D'), ocupado (0/1), pasajero.
Menú:
1. **Reservar**: pedir fila y columna; si está libre pedir nombre; si está ocupado avisar y dejar elegir otro.
2. **Cancelar**: si está reservado liberarlo; si ya estaba libre avisar.
3. **Mostrar estado**: todos los asientos, libres u ocupados (con nombre).
4. **Buscar reservas por pasajero**: pedir nombre, mostrar sus asientos, y **cuántos libres y cuántos ocupados hay en total**.
5. Salir.

### Pistas para la opción 4 (la que te falta)
<details><summary>Abrir solo si te trabaste</summary>

- Pedí el nombre con `fgets` + `strcspn` (igual que en `reservarAsiento`).
- Necesitás **dos `for` anidados** (filas y columnas), como en `mostrarEstado`.
- Adentro: si el asiento está ocupado **y** el nombre coincide → lo mostrás y sumás 1 a un contador de "encontrados". Para comparar cadenas: `strcmp(a, b) == 0`.
- En el mismo recorrido podés ir contando ocupados (y los libres salen de `FILAS * COLUMNAS - ocupados`).
- Al final: si "encontrados" quedó en 0, avisás que ese pasajero no tiene reservas.
- Extra: si querés que "juan" encuentre a "Juan", tendrías que pasar las dos cadenas a minúscula antes de comparar (mirá `mayu` en `01_cadenas`).
</details>

## 5. La Biblioteca Nacional (repaso que inventaste)
`Libro { int id; char titulo[40]; int anio; }`
- Fase 1: preguntar cuántos libros → `malloc` → cargar → guardar **todo el arreglo** en `biblioteca.dat` (`"ab"`).
- Fase 2: función **recursiva** que cuente los publicados antes del 2000. `free`.
- Fase 3: leer `biblioteca.dat` (`"rb"`, lectura adelantada) y escribir los clásicos en `clasicos.txt` (`"w"`, `fprintf`).

## 6. El sistema del kiosco
`Producto { int codigo; char nombre[30]; float precio; }` → `malloc` → cargar → `ticket.txt` con `fprintf` → función recursiva que sume todos los precios → `free`.

## 7. El torneo de videojuegos
`Jugador { char nombre[30]; int puntaje; }` → `malloc` → cargar → `ranking.dat` con `"ab"` (no borrar torneos anteriores) → `free` → leer con lectura adelantada y listar.
