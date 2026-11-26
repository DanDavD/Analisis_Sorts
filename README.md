# Análisis de algoritmos de ordenamiento

Implementación en C++ y medición de tiempos de **Insertion, Selection, Bubble, Merge, Heap y Quick Sort**, con entradas desde n = 10 hasta n ≈ 2,684 millones.

## Archivos

| Archivo | Descripción |
|---|---|
| `sorts.cpp` | Los 6 algoritmos y el programa de medición |
| `resultados.csv` | Tiempos medidos (`iteracion,n,algoritmo,segundos`) |
| `resultados.xlsx` | Datos, gráficas y análisis completo |
| `generar_excel.py` | Script que genera el Excel a partir del CSV (requiere `openpyxl`) |

## Cómo ejecutar

```bash
clang++ -O2 -std=c++17 sorts.cpp -o sorts
./sorts
```

El programa pide:
1. **Número de iteraciones**: en cada una el tamaño n se duplica (empieza en 10).
2. **Tamaño máximo para los O(n²)**: a partir de ese n se omiten Insertion, Selection y Bubble.

En cada iteración los 6 algoritmos ordenan una copia del mismo arreglo aleatorio (semilla 42), en este orden: Insertion, Selection, Bubble, Merge, Heap, Quick. Se verifica que el resultado quede ordenado. El CSV se escribe fila por fila.

> Ojo: ejecutar el programa sobrescribe `resultados.csv`.

Para regenerar el Excel:

```bash
python3 -m venv .venv && .venv/bin/pip install openpyxl
.venv/bin/python generar_excel.py
```

## Condiciones de la prueba

- MacBook Air (Apple Silicon), 16 GB de RAM, C++ con `-O2`.
- Se usó 30 iteraciones y límite de 200,000 para los O(n²).
- Iteraciones 1–15 (n = 10 a 163,840): los 6 algoritmos con los mismos tamaños.
- Iteraciones 16–29: solo Merge, Heap y Quick. Insertion, Selection y Bubble se omitieron porque su tiempo crece de forma cuadrática (con n = 163,840 tardaban 1.5, 10.5 y 12.1 s).
- Merge y Heap llegaron a n = 2,684,354,560 (iteración 29); Quick a n = 1,342,177,280 (iteración 28). La corrida se detuvo manualmente en la iteración 29, con el equipo usando swap.

## Resultados principales

| Algoritmo | Teoría | Pendiente log-log | Factor al duplicar n |
|---|---|---|---|
| Insertion | O(n²) | 1.71 | 3.4× |
| Selection | O(n²) | 1.74 | 3.4× |
| Bubble | O(n²) | 1.95 | 4.05× |
| Merge | O(n log n) | 1.03 | 2.15× |
| Heap | O(n log n) | 1.23 | 2.39× |
| Quick | O(n log n) | 1.03 | 2.06× |

- Los O(n²) multiplican su tiempo por ~4 al duplicar n; los O(n log n) por ~2.
- Heap Sort pasó de ser 2.5× más lento que Merge (n = 10 M) a 22× (n = 1,342 M), probablemente por la mala localidad de memoria y el uso de swap.
- Con n ≥ 1,342 M los datos superan la RAM de 16 GB; ese fue el límite práctico.

El análisis completo y las 13 gráficas están en `resultados.xlsx`.
