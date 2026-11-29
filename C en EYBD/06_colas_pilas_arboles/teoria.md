# 06 · Estructuras dinámicas: nodos, colas, pilas y árboles (ABB)

> Fuente: `colas/colas.c` (código del profe Pécora), PDF "Árboles de búsqueda binaria" (Pécora, 2º cuatri).

## El nodo: la pieza de lego
Un **nodo** es un struct que guarda un dato **y un puntero a otro nodo igual**. Así se encadenan como vagones de tren, cada uno pidiendo su memoria con `malloc`.
```c
typedef struct elemento
{
    int dato;
    struct elemento *sig;   // apunta al vagón siguiente (o NULL si es el último)
} nodo;
```
Ojo: adentro hay que escribir `struct elemento *sig` porque el nombre `nodo` todavía no existe en esa línea.

```
 p (frente)                                q (final)
   │                                         │
   ▼                                         ▼
 ┌────┬───┐    ┌────┬───┐    ┌────┬───┐   ┌────┬──────┐
 │ 10 │ ●─┼──► │ 20 │ ●─┼──► │ 30 │ ●─┼──►│ 40 │ NULL │
 └────┴───┘    └────┴───┘    └────┴───┘   └────┴──────┘
```

### `->` vs `.`
- Con una variable struct: `r.dato`.
- Con un **puntero** a struct: `p->dato` (es lo mismo que `(*p).dato`).

### ¿Por qué `nodo **p`?
Si una función tiene que **cambiar hacia dónde apunta** el puntero del `main` (por ejemplo, el frente de la cola cuando estaba vacía), le tenés que pasar la **dirección del puntero**: `acolar(r, &p, &q)`. Adentro se usa `*p`.
Es lo mismo que pasar `&numero` para que una función modifique un int, pero un nivel más arriba.

## Cola (FIFO: First In, First Out)
Como la fila del súper: el primero que llega es el primero que se atiende.
- Se **agrega por el final** (`q`) → `acolar`.
- Se **saca por el frente** (`p`) → `desacolar`.

| Operación | Qué hace |
|---|---|
| `nuevonodo(r)` | `malloc` de un nodo, copia el dato, `sig = NULL` |
| `acolar(r, &p, &q)` | si la cola está vacía, el nuevo es el frente; si no, `q->sig = nuevo`. Siempre `q = nuevo` |
| `desacolar(&p)` | guarda el dato del frente, avanza `p = p->sig`, hace `free` del viejo |
| `listar(p)` | recorre de frente a final (el profe lo hace **recursivo**) |
| `vaciar(&p)` | desacola y libera todos |

## Pila (LIFO: Last In, First Out)
Como una pila de platos: el último que ponés es el primero que sacás. Solo hace falta **un** puntero (el tope).
- `apilar` (push): el nuevo apunta al tope viejo y pasa a ser el tope.
- `desapilar` (pop): saco el del tope y el tope pasa a ser el siguiente.

## Árbol Binario de Búsqueda (ABB / BST)
Estructura **jerárquica** y **no lineal**. Cada nodo tiene **0, 1 o 2 hijos**:
- todo lo de la **izquierda** es **menor** que el padre,
- todo lo de la **derecha** es **mayor**,
- y eso se repite en cada subárbol (por eso todo se programa con **recursividad**).

```c
typedef struct arbol nodo;
struct arbol
{
    int info;
    int cont;      // cuántas veces se insertó ese valor (si se repite, no se crea otro nodo)
    nodo *izq;
    nodo *der;
};
```

### Vocabulario (preguntas de trivia)
- **Raíz**: el nodo de arriba de todo, no tiene padre.
- **Padre / hijo / hermanos**: hermanos = mismo padre.
- **Hoja**: nodo sin hijos.
- **Subárbol**: un nodo con todos sus descendientes.
- **Altura**: cantidad de niveles del camino más largo de la raíz a una hoja.

### ¿Por qué es rápido? O(log₂ n)
En cada paso descartás **la mitad** del árbol (vas a izquierda o derecha). log₂(n) = cuántas veces podés dividir n por 2 hasta llegar a 1.
Para n = 16: 16→8→4→2→1 = 4 pasos. Con 1.000.000 de datos, unos 20 pasos (si el árbol está equilibrado).
⚠️ Si cargás los datos **ya ordenados** (ej. 08, 10, 13, 17, 19) el árbol queda como una lista torcida y se pierde la ventaja.

### Insertar (`consarbol` del profe)
Comparo con el nodo actual: si es menor bajo por la izquierda, si es mayor por la derecha, si es igual sumo `cont`. Cuando llego a un `NULL`, ahí creo el nodo.

### Buscar
Igual que insertar pero sin crear: si llego a NULL, no está.

### Recorridos
| Recorrido | Orden | Para qué sirve |
|---|---|---|
| **Pre-orden** | **R**aíz, **I**zq, **D**er | copiar el árbol |
| **In-orden** | **I**zq, **R**aíz, **D**er | ¡sale **ordenado** de menor a mayor! |
| **Pos-orden** | **I**zq, **D**er, **R**aíz | borrar el árbol (primero los hijos) |
| **A lo ancho** | nivel por nivel | (se hace con una cola) |

Ejemplo del PDF, cargando **35, 12, 38, 3, 15, 5, 36, 45, 37, 50**:
```
              35
           /      \
         12        38
        /  \      /  \
       3    15  36    45
        \         \     \
         5        37    50
```
- Pre-orden (RID): `35 12 3 5 15 38 36 37 45 50`
- In-orden  (IRD): `3 5 12 15 35 36 37 38 45 50`
- Pos-orden (IDR): `5 3 15 12 37 36 50 45 38 35`

Truco para hacerlo a mano: en pre-orden anotás el nodo **la primera vez** que pasás; en in-orden cuando pasás **por abajo**; en pos-orden **la última vez** (cuando ya volviste de los dos hijos).

### Eliminar un nodo: 3 casos
1. **Es hoja** → lo borro y listo.
2. **Tiene un solo hijo** → el padre pasa a apuntar a ese hijo.
3. **Tiene dos hijos** → lo reemplazo por:
   - **la mayor de las menores** (el más a la derecha del subárbol izquierdo) ← lo que hace la función `sustituir` del profe, **o**
   - **la menor de las mayores** (el más a la izquierda del subárbol derecho) ← lo que usa en los ejemplos de las diapositivas.

   Las dos son válidas; fijate cuál pide el enunciado.

Ejemplo: borrar el **38** del árbol de arriba (tiene dos hijos: 36 y 45).
- Menor de las mayores → el 45 no tiene hijo izquierdo, así que es el 45: sube el 45.
- Mayor de las menores → el más a la derecha de {36, 37} es el 37: sube el 37.

## Archivos de esta carpeta
- `cola.c` → la cola del profe (`colas/colas.c`) sin `conio.h` y con un bug corregido.
- `pila.c` → lo mismo pero LIFO.
- `abb.c` → insertar, buscar, los 3 recorridos, altura y eliminar, con los datos del PDF.
