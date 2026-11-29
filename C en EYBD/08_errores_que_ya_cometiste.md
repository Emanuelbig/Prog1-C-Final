# 08 · Errores que ya cometiste (y cómo no repetirlos)

Revisé todos tus `.c` de `Estructura y Base de Datos/`. Estos son los errores reales que encontré. Es la mejor lista para estudiar: son **tus** errores, los que vas a tender a repetir en el parcial.

Leyenda: ❌ no compila o se rompe · ⚠️ compila pero da mal · 🟡 mala práctica

---

## Cadenas y entrada por teclado

| # | Dónde | Qué pasó | Cómo va |
|---|---|---|---|
| 1 | ❌ `clase 1/clase1.c` | Tres `int main()` en el mismo archivo | **Un solo `main` por programa.** Los otros, comentados o en otro `.c` |
| 2 | ❌ `clase 1/clase1.c`, `Repaso programacion/voladas.c` | `char *name[80] = "..."` | Eso es un arreglo de 80 punteros. Va `char name[80]` o `char *name` |
| 3 | ⚠️ `clase 2/ejercicio 2 clase1.c` | `fgets(cad, sizeof(81), stdin)` | `sizeof(81)` = tamaño de un int (4) → lee 3 letras. Va `fgets(cad, 81, stdin)` (con puntero no sirve `sizeof(cad)`) |
| 4 | ⚠️ mismo archivo | `for(i=0; i<cad[i]; i++){ return i; }` en `largocad` | Devuelve 0 en la primera vuelta. Va `for (i = 0; cad[i]; i++) {}` y el `return i` **afuera** |
| 5 | ⚠️ `ejercicio amplitud termica/agenda.c` | `scanf("%[^\n]", contacto.telefono)` con `telefono` **int** | Para int: `scanf("%d", &contacto.telefono)` |
| 6 | ⚠️ `1er Parcial/other/catalogo.c` | `scanf("%d", &r.precio)` con `precio` **float** | `%f` para float, `%d` para int, `%s` para cadena, `%c` para char |
| 7 | ❌ `clase 5/ejModeloParcial1.c` | `scanf("%d", clima_nuevo.cod_ciu)` | Falta el `&`. Sin `&`, scanf escribe en cualquier lado. (Las cadenas **no** llevan `&`) |
| 8 | 🟡 varios (`bibliotecaEjRepaso.c`, `ej01AmplitudTermica.c`, kiosco, torneo) | `gets(...)` | `gets` fue eliminada del C moderno. Usá `fgets` + `strcspn` |
| 9 | 🟡 varios | `fflush(stdin)` | Anda en Windows, pero no es estándar. Alternativa: `while (getchar() != '\n');` |
| 10 | ⚠️ `clase 5/codigoMorse.c` | `strcspn(renglon, "\nr\n")` | Era `"\r\n"` |

## Bucles y variables

| # | Dónde | Qué pasó | Cómo va |
|---|---|---|---|
| 11 | ⚠️ `clase 5/codigoMorse.c` | `for (int i; i < total_simbolos; i++)` | `i` sin inicializar arranca con basura. Va `int i = 0` |
| 12 | ⚠️ `clase 3/clase3.c` | `cadena[longitud - 1] = caracter;` quedó **afuera** del `while` | Solo se guardaba el último carácter. Va adentro (ver `03_memoria_dinamica/cadena_que_crece.c`) |
| 13 | 🟡 `clase 3/clase3.c` | `cadena = realloc(cadena, ...)` directo | Si falla, perdés el bloque viejo. Usá una variable `temp` |
| 14 | ❌ `clase 4/archivos de texto/contarLasVocalesDePalabras.c` | `for (size_t i = 0; i < count; i++)` con `count` que no existe | No compila. Además faltaba `fclose` y `return 0` |
| 15 | ⚠️ mismo archivo | imprimía `vocalesTotal` (acumulado) en cada renglón | Un contador **por renglón** que se reinicia adentro del while y otro **total** afuera |
| 16 | ⚠️ `clase 4/ejerciciobinario.c` | `renglon[cont++] = c;` pisaba el renglón leído en vez de recorrerlo | Para pasar "01000001" a decimal: recorrer `renglon[i]`, y por cada letra `acum = acum * 2 + (renglon[i] - '0')` |

## Funciones y prototipos

| # | Dónde | Qué pasó | Cómo va |
|---|---|---|---|
| 17 | ❌ `Repaso programacion/ejercicioRepasoProgramacion.c` (AeroSky) | A `reservarAsiento` le falta una `}` | gcc: "expected declaration or statement at end of input" = **te falta una llave**. Indentá bien y se ve enseguida |
| 18 | ⚠️ `1er Parcial/Ejercicio02GestiondeVentalModeloParcial.c` | `void inicializarDatos();` adentro del `main` | Eso **declara**, no llama. Para llamar: `inicializarDatos();` (sin el tipo) |
| 19 | ❌ mismo archivo | El parámetro `FILE *archClientes` se vuelve a declarar adentro de la función | O lo recibís por parámetro o lo declarás adentro, no las dos |
| 20 | ❌ mismo archivo | `void mostrarDatos(...) { return 0; }` | Una función `void` no devuelve nada: `return;` |
| 21 | 🟡 `1er Parcial/other/catalogo.c` | `cargar(FILE *x);` sin tipo de retorno | Siempre poné el tipo: `void cargar(FILE *x);` |
| 22 | ❌ mismo archivo | `char nombreArchivo = "catalogo.dat";` | Una cadena va en `char *` o `char[]`, no en un `char` solo |
| 23 | ❌ `ejercicio amplitud termica/beginners2.c` | `typedef struct tproducto {...};` sin nombre al final | `typedef struct {...} tproducto;` |
| 24 | ⚠️ mismo archivo | `fopen("productos.dat", "wb");` sin guardar el resultado | `archivo = fopen(...)`. Si no, `archivo` queda con basura |

## Archivos

| # | Dónde | Qué pasó | Cómo va |
|---|---|---|---|
| 25 | ⚠️ `1er Parcial/bibliotecaEjRepaso.c` | `fwrite(libros_arreglo, sizeof(Libros), 1, archivo)` | Se guardaba solo el primero. El 3er parámetro es **cuántos**: `cantidad` |
| 26 | ❌ mismo archivo | `fprintf("\n%-30i ...", ...)` sin el archivo | `fprintf(archivo_text, "...", ...)`: el archivo va **primero** |
| 27 | ⚠️ mismo archivo | `fread(...)` **antes** de chequear si `archivo` era NULL | Primero validar, después leer |
| 28 | ⚠️ `1er Parcial/ejercicio amplitud termica/ej01AmplitudTermica.c` | `printf` con 5 valores y solo 4 `%` → la amplitud no se mostraba | Contá: **un `%` por cada valor** |
| 29 | ⚠️ `clase 4/archivos de texto/contarcantidadpalabrasnuevoarchivo.c` | Abrís `lorem.txt` con `"w"` | `"w"` **borra** el archivo. Para leer es `"r"`. Además `archivo1` nunca se cerraba |
| 30 | ⚠️ `1er Parcial/other/catalogo.c` | Abrir con `"ab+"` y querer actualizar precios | En `"ab+"` toda escritura va al final aunque hagas `fseek`. Para modificar: `"rb+"` |
| 31 | ⚠️ `clase 4/archivos binarios.c` | El tercer `fopen` (para contar) nunca se cierra | Cada `fopen` con su `fclose` |
| 32 | 🟡 casi todos | Rutas absolutas a `OneDrive\...` o `F:\Desktop E\...` | Esas carpetas ya no existen → "no abre". Usá rutas relativas (`"datos.dat"`) |

## Estructuras dinámicas

| # | Dónde | Qué pasó | Cómo va |
|---|---|---|---|
| 33 | ⚠️ `colas/colas.c` (código del profe) | `case 2: if (verificar(p) != NULL) r = desacolar(&p); dato_eliminado(r);` | Sin llaves, el `if` solo abarca la primera línea: con la cola vacía muestra basura. **Poné llaves siempre** |

---

## Las 5 reglas que salen de todo esto
1. **Un `%` por cada valor** en `printf`/`scanf`, y del tipo correcto (`%d` int, `%f` float, `%s` cadena, `%c` char).
2. **`&` en `scanf`** para todo menos cadenas.
3. **Cada `fopen`: validar NULL, y su `fclose`.** `"w"` borra, `"ab+"` no modifica, `"rb+"` modifica.
4. **El 3er parámetro de `fwrite`/`fread` es la cantidad.**
5. **Llaves siempre en `if`/`for`/`while`**, y compilá seguido: si gcc dice "end of input", te falta una `}`.
