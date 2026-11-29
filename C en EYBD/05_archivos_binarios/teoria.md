# 05 · Archivos binarios

> Fuente: clase 4 de EyBD, PDF "Archivos de texto y binarios" (Pécora), `amplitudTermicaPorElProfe.c`, tu `teoria.md`.

## Texto vs binario
| | Texto (`.txt`) | Binario (`.dat`) |
|---|---|---|
| Qué guarda | caracteres que se pueden leer con el Bloc de notas | los bytes **tal cual están en memoria** (structs, int, float) |
| Se abre con | `"r"`, `"w"`, `"a"` | lo mismo + **`b`**: `"rb"`, `"wb"`, `"ab"`, `"rb+"` |
| Funciones | `fgets`, `fputs`, `fprintf` | **`fread`, `fwrite`** |
| Acceso | secuencial | secuencial **y directo** (`fseek`) |
| Ventaja | portable, lo ve cualquiera | rápido, guardás un struct entero de una |

La `b` le dice a C que no toque nada (no convierte saltos de línea ni caracteres de control).

## Modos de apertura binarios
| Modo | Para qué | Si no existe | Si existe |
|---|---|---|---|
| `"rb"` | leer | NULL | lee |
| `"wb"` | escribir de cero | lo crea | **lo borra** |
| `"ab"` | agregar al final | lo crea | agrega sin borrar |
| `"rb+"` | **leer y modificar** | NULL | no borra ✅ el que se usa para modificar |
| `"wb+"` | crear, escribir y leer | lo crea | lo borra (lo usa el profe en amplitud térmica) |
| `"ab+"` | leer y agregar | lo crea | ⚠️ **toda escritura va al final** aunque hagas fseek → no sirve para modificar |

## fwrite y fread (misma firma, "espejo")
```c
fwrite(&dato, sizeof(dato), 1, archivo);   // guarda 1 dato
fread (&dato, sizeof(dato), 1, archivo);   // lee 1 dato
```
| Parámetro | Qué es |
|---|---|
| `&dato` | **dirección** de la variable (si es un arreglo, el nombre solo ya es la dirección) |
| `sizeof(dato)` | cuántos bytes pesa **uno** |
| `1` | **cuántos** guardo/leo en esta llamada |
| `archivo` | el `FILE*` |

Guardar un arreglo entero de una:
```c
fwrite(vector, sizeof(Cliente), cantidad, archivo);   // "cantidad", no 1
```
⚠️ En `bibliotecaEjRepaso.c` pusiste `1` y se guardaba solo el primer libro.

Los dos **devuelven cuántos elementos pudieron** leer/escribir. `fread` devuelve 0 cuando ya no hay más.

⚠️ El struct que usás para **leer** tiene que ser **idéntico** al que usaste para **escribir** (mismos campos, mismo orden, mismos tamaños). Si no, leés basura.

## Leer todo el archivo: 2 formas válidas
**A) Lectura adelantada (la del profe, la que te van a pedir):**
```c
fread(&r, sizeof(r), 1, archivo);        // 1. leo ANTES del while
while (!feof(archivo)) {                 // 2. mientras NO llegué al final
    printf(...);                         // 3. proceso
    fread(&r, sizeof(r), 1, archivo);    // 4. leo el SIGUIENTE al final de la vuelta
}
```
¿Por qué así? `feof` recién da verdadero **después** de que un `fread` falló. Si hacés
```c
while (!feof(archivo)) { fread(...); printf(...); }   // ❌ MAL
```
el último `fread` falla, pero igual imprimís → **el último registro sale dos veces**.

**B) Usando lo que devuelve fread (más corta):**
```c
while (fread(&r, sizeof(r), 1, archivo) == 1) {
    printf(...);
}
```
Las dos andan. En el parcial de Pécora usá la A; si usás la B, sabé explicar por qué funciona.

## Moverse en el archivo: fseek, ftell, rewind
```c
fseek(archivo, desplazamiento_en_bytes, desde_donde);
```
| `desde_donde` | Significa |
|---|---|
| `SEEK_SET` | desde el **principio** |
| `SEEK_CUR` | desde donde **estoy ahora** |
| `SEEK_END` | desde el **final** |

- `rewind(archivo)` = `fseek(archivo, 0L, SEEK_SET)` → volver al principio (antes de buscar de nuevo).
- `ftell(archivo)` → en qué byte estoy (`long`).
- Ir al registro número `n` (empezando en 0): `fseek(archivo, n * sizeof(Registro), SEEK_SET);` ← **acceso directo**.

## Contar registros sin leerlos (fórmula del PDF)
```c
fseek(archivo, 0, SEEK_END);                       // voy al final
cantidad = ftell(archivo) / sizeof(Registro);      // bytes totales / bytes de uno
```
Si el archivo pesa 120 bytes y cada registro 24 → hay 5.

## Modificar un registro (el "gran truco")
Abrís con `"rb+"`, buscás leyendo, y cuando lo encontrás el cursor quedó **justo después** del registro. Retrocedés uno y lo pisás:
```c
// ...ya leí el registro r con fread y es el que busco...
r.cuenta += importe;                                   // lo cambio en la RAM
fseek(archivo, -(long)sizeof(Cliente), SEEK_CUR);      // retrocedo 1 registro
fwrite(&r, sizeof(Cliente), 1, archivo);               // lo piso
```
- El `(long)` es porque `sizeof` es un número sin signo; ponerle menos sin castear es un clásico error silencioso.
- Otra forma (la de tu `teoria.md`): contar en qué posición `pos` está y hacer `fseek(archivo, pos * sizeof(Producto), SEEK_SET)`.
- Regla de C: entre un `fread` y un `fwrite` (o al revés) sobre el mismo archivo tiene que haber un `fseek` (o `rewind`). Si no, el comportamiento es indefinido.

## Validar que un código no exista (control de duplicados)
El patrón de amplitud térmica: antes de dar de alta, recorrés el archivo buscando el código.
```c
rewind(archivo);
existe = 0;
fread(&r, sizeof(r), 1, archivo);
while (!feof(archivo)) {
    if (r.cod_ciu == codigo) { existe = 1; break; }
    fread(&r, sizeof(r), 1, archivo);
}
if (!existe) {
    fseek(archivo, 0L, SEEK_END);       // me paro al final para agregar
    ...cargo r...
    fwrite(&r, sizeof(r), 1, archivo);
}
```

## Pasar de binario a texto ("el puente")
Abrís el `.dat` con `"rb"` y el `.txt` con `"w"`, recorrés con lectura adelantada y lo que cumple la condición lo escribís con `fprintf(txt, ...)`. Es la Fase 3 de tu `bibliotecaEjRepaso.c`; ahí el único error era que a `fprintf` le faltaba el archivo como primer parámetro.

## Funciones que reciben FILE* (estilo del profe)
Pécora abre el archivo una vez en el `main` y se lo pasa a funciones:
```c
void cargar(FILE *x);
float mostrar(FILE *x);      // devuelve la amplitud máxima
void maxamp(FILE *x, float y);
int error(char *x);          // imprime y devuelve 1 → exit(error(nomarch));
```
`fprintf(stderr, ...)` escribe en la salida de errores (sale en pantalla igual que printf).

## Archivos de esta carpeta
- `alta_y_listado.c` → el ejemplo del PDF (nombre y edad): cargar con `"ab"`, listar con lectura adelantada, contar con `ftell`, leer el registro N con acceso directo.
- `clientes_buscar_modificar.c` → alta con código único, listado, búsqueda por código y modificación con `"rb+"` + `fseek` hacia atrás.
- Los ejercicios completos con binarios (amplitud térmica, gestión de ventas) están en `07_ejercicios_tipo_parcial/`.
