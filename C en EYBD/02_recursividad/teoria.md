# 02 · Recursividad

> Fuente: clase 2 de EyBD, PDF "Manejo de cadenas y recursividad" y "Práctica recursividad" (Pécora).

## Qué es
Una función **recursiva** es una función que **se llama a sí misma** con un problema **más chico**, hasta llegar a uno tan chico que ya sabe la respuesta.

Analogía: una fila de gente y querés saber cuántos hay. Le preguntás al último: "¿cuántos hay hasta vos?". Él no sabe, le pregunta al de adelante… hasta que el primero dice "yo soy 1". Y la respuesta vuelve para atrás sumando 1 en cada persona.

## Las 2 partes OBLIGATORIAS
1. **Caso base** (condición de corte): la respuesta que ya se sabe. Frena las llamadas.
2. **Paso recursivo**: la función se vuelve a llamar con un valor que se **acerca** al caso base.

Sin caso base → se llama infinitamente → **stack overflow** (se llena la pila y el programa se cae).

```c
int factorial(int n)
{
    if (n <= 1)                     // 1. CASO BASE
        return 1;
    return n * factorial(n - 1);    // 2. PASO RECURSIVO (n-1 se acerca a 1)
}
```

## La pila de llamadas (call stack)
Cada llamada queda "en espera" apilada, como platos. Cuando se llega al caso base, se resuelven **de adentro hacia afuera**:

```
factorial(5) = 5 * factorial(4)
                   factorial(4) = 4 * factorial(3)
                                      factorial(3) = 3 * factorial(2)
                                                         factorial(2) = 2 * factorial(1)
                                                                            factorial(1) = 1   ← caso base
                                                         2 * 1 = 2
                                      3 * 2 = 6
                   4 * 6 = 24
5 * 24 = 120
```
La pila se **arma** de arriba hacia abajo y el resultado **vuelve** de abajo hacia arriba.

## Seguimiento que el profe hizo en clase: `Suma(3, 2, &k)`
Idea: `a + b` = `(a + (b-1)) + 1`. Caso base: si `b == 0`, el resultado es `a`.
```c
void suma(int a, int b, int *s)
{
    if (b == 0)
        *s = a;                 // caso base
    else
    {
        suma(a, b - 1, s);      // primero baja...
        *s = *s + 1;            // ...y AL VOLVER suma 1
    }
}
```
```
suma(3,2,s)  b=2 → llama suma(3,1,s)
  suma(3,1,s)  b=1 → llama suma(3,0,s)
    suma(3,0,s)  b=0 → *s = 3        ← caso base
  vuelve: *s = 3 + 1 = 4
vuelve: *s = 4 + 1 = 5               → k = 5
```
Fijate que el resultado se devuelve **por puntero** (`int *s`) y no con `return`. Las dos formas son válidas.

## Recursión sobre arreglos y cadenas (lo que más toman)
Con arreglos el truco es achicar el **tamaño**:
```c
int sumar(int v[], int n)
{
    if (n == 0) return 0;                       // arreglo vacío: suma 0
    return v[n - 1] + sumar(v, n - 1);          // el último + la suma del resto
}
```
Con cadenas se agrega un parámetro **posición** que hace de `i`:
```c
void algo(char x[], int pos)
{
    if (x[pos] == '\0') return;   // caso base: llegué al final
    ...                           // hago algo con x[pos]
    algo(x, pos + 1);             // sigo con la siguiente
}
```
Este mismo molde lo usaste para contar libros clásicos (`bibliotecaEjRepaso.c`) y sumar precios (`ejercicioKioscoInventado.c`):
```c
if (cantidad == 0) return 0;
if (arreglo[cantidad - 1].anio < 2000) return 1 + clasicos(arreglo, cantidad - 1);
else                                   return 0 + clasicos(arreglo, cantidad - 1);
```

## Imprimir al revés "gratis" con la pila (Ejercicio 04 bis)
Si la función **primero se llama** y **después imprime**, las letras salen al revés, porque se imprimen cuando la pila se desarma:
```c
void recu(char x[], int y)
{
    if (x[y])            // mientras no sea '\0', sigo bajando
        recu(x, y + 1);
    printf("%c", x[y - 1]);   // imprimo AL VOLVER
}
// se llama recu(cad, 1) porque imprime x[y-1]
```
Regla: **lo que está antes de la llamada se hace a la ida (en orden), lo que está después se hace a la vuelta (al revés).**

## Recursión doble (Fibonacci)
En tu `ejercicio2.c` anotaste "esto es recursividad doble, debería preguntarlo en clase".
```c
return fib(n - 1) + fib(n - 2);   // se llama DOS veces
```
Funciona, pero cada llamada abre 2, que abren 4, 8… → recalcula lo mismo muchas veces. `fib(40)` ya tarda. Para el parcial alcanza con saber que **es correcta pero ineficiente** y que la versión con un `for` es mucho más rápida.

## Iterativa vs recursiva (comparación del PDF)
| Iterativa | Recursiva |
|---|---|
| Usa `for`/`while` con un índice | Usa la pila de llamadas, cada paso es un "frame" |
| Más directa y gasta menos memoria | Más elegante, se parece a la definición matemática |
| No se cuelga por profundidad | Si son muchísimas llamadas → stack overflow |

## Detalles que te pueden tomar
- `int` aguanta hasta ~2.147 millones → `factorial(13)` ya se pasa (da cualquier cosa). Si piden más, usar `long long`.
- `contar_digitos(0)` tiene que dar 1, y con negativos hay que sacar el signo primero.
- Potencia: caso base `exponente == 0 → 1`.
- MCD de Euclides: `mcd(a, b) = mcd(b, a % b)`, caso base `b == 0 → a`.

## Archivos de esta carpeta
- `recursivos_numeros.c` → factorial, fibonacci, suma de naturales, potencia, contar dígitos, `suma(a,b,*s)`.
- `recursivos_cadenas_arreglos.c` → invertir cadena, imprimir al revés, sumar arreglo, contar en arreglo de structs.
- `practica_te_toca.md` → ejercicios 7 a 10 de la práctica, **sin resolver**, con pistas.
