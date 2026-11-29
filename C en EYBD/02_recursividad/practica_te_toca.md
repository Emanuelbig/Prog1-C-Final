# Práctica de recursividad: los que te faltan (7 a 10)

De la "Práctica recursividad" de Pécora hiciste del 1 al 6 (están en `Estructura y Base de Datos/clase 2/ejercicios/`). Estos 4 no los tenés hechos. **Hacelos vos** y probalos; abajo hay pistas para cuando te trabes, no la solución.

Para cada uno, antes de escribir código, contestá en un papel:
1. ¿Cuál es el **caso base**? (la respuesta que ya sé sin pensar)
2. ¿Con qué valor **más chico** me vuelvo a llamar?
3. ¿Qué hago con lo que me devuelve la llamada?

---

### 7. MCD con Euclides
Calcular el máximo común divisor de dos números de forma recursiva.

<details><summary>Pista</summary>

El MCD de `a` y `b` es el mismo que el de `b` y `a % b`. Cuando el segundo número es 0, el MCD es el primero.
Probá a mano: mcd(48, 18) → mcd(18, 12) → mcd(12, 6) → mcd(6, 0) → 6.
</details>

### 8. ¿El número es palíndromo?
Ej: 12321 sí, 1231 no.

<details><summary>Pista</summary>

Dos caminos:
- Armar el número dado vuelta con una recursiva que reciba `(n, acumulado)`: en cada paso `acumulado = acumulado * 10 + n % 10` y te llamás con `n / 10`. Caso base `n == 0` → devolvés `acumulado`. Después comparás con el original.
- O pasarlo a cadena con `sprintf(cad, "%d", n)` y usar el mismo molde de `invertir_cadena`: comparás las puntas `cad[inicio]` y `cad[fin]`; si son distintas → no es; si se cruzan → sí es.
</details>

### 9. Suma de los dígitos
Ej: 4521 → 4+5+2+1 = 12.

<details><summary>Pista</summary>

Es casi igual a `contar_digitos`, pero en vez de sumar 1 sumás el último dígito (`n % 10`) y te llamás con `n / 10`.
</details>

### 10. Imprimir del 1 al N
Sin `for` ni `while`.

<details><summary>Pista</summary>

Acordate de la regla de `recu`: lo que va **antes** de la llamada sale a la ida, lo que va **después** sale a la vuelta.
Si te llamás con `n - 1` y **después** imprimís `n`, ¿en qué orden salen? ¿Y si imprimís antes?
Caso base: `n == 0` → no hacés nada.
</details>

---

### Bonus que puede caer
- Buscar un valor en un arreglo de forma recursiva (devolver la posición o -1).
- Encontrar el máximo de un arreglo recursivamente: `max(v, n)` = el mayor entre `v[n-1]` y `max(v, n-1)`.
- Contar cuántas veces aparece una letra en una cadena (molde con `pos`).

Cuando los tengas, pasámelos y te los reviso.
