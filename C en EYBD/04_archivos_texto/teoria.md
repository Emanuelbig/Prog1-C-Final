# 04 · Archivos de texto

> Fuente: clase 3 y 4 de EyBD, PDF "Archivos de texto y binarios" (Pécora), tu `1er Parcial/teoria.md`.

## Qué es un archivo en C
Un archivo se maneja con un **flujo (stream)**: una "manguera" de datos que conecta tu programa con el disco. Todo está en `<stdio.h>` (estándar ANSI C) y se maneja con un **puntero a `FILE`**, que es el "control remoto" del archivo.

```c
FILE *archivo;
```

## Estados: abierto y cerrado
- **Abierto**: con `fopen()`. El puntero queda vinculado al archivo y podés leer/escribir.
- **Cerrado**: con `fclose()`. Lo que estaba en el buffer (memoria intermedia) **recién ahí** se vuelca al disco.
- **Si no cerrás, podés perder datos o corromper el archivo.** Siempre `fclose`.

## Tipos según el acceso (pregunta teórica típica)
| Tipo | Cómo se accede | Ejemplo |
|---|---|---|
| **Secuencial** | en orden, del principio al fin | archivos `.txt`, logs |
| **Acceso directo** | saltás a cualquier registro sin leer los anteriores (`fseek`, `ftell`) | binarios con structs |
| **Indexado** | secuencial + tabla de índices para buscar por clave | la base de los motores de bases de datos |

## Modos de apertura (texto)
| Modo | Qué hace | Si no existe | Si existe |
|---|---|---|---|
| `"r"` | leer | **devuelve NULL** | lee desde el principio |
| `"w"` | escribir | lo crea | **lo BORRA** y empieza de cero |
| `"a"` | agregar al final | lo crea | escribe al final, no borra |
| `"r+"` | leer y modificar | NULL | no borra |
| `"w+"` | escribir y leer | lo crea | lo borra |
| `"a+"` | leer y agregar | lo crea | escribe siempre al final |

⚠️ Abrir con `"w"` un archivo que querías leer lo deja vacío (te pasó en `contarcantidadpalabrasnuevoarchivo.c` con `lorem.txt`).

## El molde de siempre
```c
FILE *archivo = fopen("datos.txt", "r");   // 1. abrir
if (archivo == NULL) {                      // 2. validar SIEMPRE (fopen devuelve NULL si falla)
    printf("No se pudo abrir\n");
    return 1;
}
...                                         // 3. leer o escribir
fclose(archivo);                            // 4. cerrar SIEMPRE
```
El profe lo escribe todo junto:
```c
if ((archivo = fopen(nombre, "w")) == NULL)
    printf("*** El archivo %s no pudo abrirse ***\n", nombre);
else { ... }
```

## Funciones para ESCRIBIR
| Función | Qué escribe | Ejemplo |
|---|---|---|
| `putc(ch, arch)` / `fputc` | un carácter | `putc('A', arch);` |
| `fputs(cad, arch)` | una cadena (no agrega `\n`) | `fputs("Hola\n", arch);` |
| `fprintf(arch, formato, ...)` | texto con formato, igual que printf | `fprintf(arch, "Total: $%.2f\n", t);` |

⚠️ `fprintf` lleva **el archivo primero**. `fprintf("%d", x)` sin archivo no compila bien (error de `bibliotecaEjRepaso.c`).

## Funciones para LEER
| Función | Qué lee | Cuándo termina |
|---|---|---|
| `getc(arch)` / `fgetc` | un carácter | devuelve `EOF` al final |
| `fgets(buf, tam, arch)` | una línea (hasta `\n` o `tam-1` letras) | devuelve `NULL` al final |
| `fscanf(arch, formato, ...)` | con formato | devuelve `EOF` |

Lectura carácter a carácter:
```c
int ch;                               // int, no char: EOF es -1
while ((ch = getc(archivo)) != EOF)
    printf("%c", ch);
```
Lectura línea a línea (la más práctica):
```c
char renglon[256];                    // el "buffer": guarda un renglón por vez
while (fgets(renglon, sizeof(renglon), archivo) != NULL)
    printf("%s", renglon);            // el renglón ya trae su \n
```
`fgets` es más segura que `gets` porque **limita** cuántos caracteres lee.

## Copiar un archivo en otro (ejercicio 1 de clase 4)
Tu analogía: "tengo un libro escrito, abro mi cuaderno, leo un renglón del libro y lo escribo en el cuaderno, hasta que se termina el libro".
```c
while (fgets(renglon, sizeof(renglon), origen) != NULL)
    fputs(renglon, destino);
```

## Contar palabras por renglón (ejercicio 2): la técnica de la bandera
Recorrés el renglón letra por letra con una bandera `dentro_de_palabra`:
- si es espacio, tab o `\n` → bajás la bandera (`false`).
- si es otra cosa **y la bandera estaba baja** → empezó una palabra nueva: la subís y sumás 1.

Así "hola   mundo" cuenta 2 aunque haya muchos espacios seguidos.

## Rutas de archivos
- **Relativa** (`"datos.txt"`): se busca en la carpeta desde donde **ejecutás** el programa (en VS Code suele ser la carpeta abierta, no la del .c).
- **Absoluta** (`"C:\\Users\\...\\datos.txt"`): en C la barra invertida se escribe **doble** `\\` (o usás `/`, que Windows también acepta).
- Muchos de tus ejercicios tenían rutas absolutas a `OneDrive` o `F:\Desktop E\...` que hoy ya no existen → por eso "no abre el archivo". En el parcial usá rutas relativas.

## `#define p printf`
El profe usa `#define p printf` y `#define s scanf` para escribir menos. Es un **reemplazo de texto** que hace el preprocesador antes de compilar. Si lo ves en un enunciado, ya sabés qué es; no hace falta que lo uses.

## Archivos de esta carpeta
- `escribir_y_leer.c` → putc hasta Enter, getc, fgets y fprintf con "a" (los 3 ejemplos del PDF + reporte).
- `copiar_archivo.c` → ejercicio 1 de clase 4 (crear origen desde teclado y copiarlo a destino).
- `contar_palabras_vocales.c` → ejercicios 2 y 3 de clase 4 (palabras y vocales por renglón).
