# Suma Paralela con OpenMP — Análisis de Métricas de Rendimiento

Proyecto de la asignatura **Programación Paralela y Distribuida** (Universidad Iberoamericana).
Implementa en **C + OpenMP** la suma de un arreglo de 200 millones de enteros y mide
**speedup, eficiencia y escalabilidad** variando el número de hilos (1, 2, 4, 8, 16),
comparando los resultados con la **Ley de Amdahl**.

**Autor:** Samuel Pina — 24-0637

## Archivos

| Archivo | Descripción |
|---------|-------------|
| `suma_paralela.c` | Programa principal: suma paralela + benchmark automático |
| `generar_graficas.py` | Genera las gráficas de speedup y eficiencia |
| `resultados.csv` | Salida de tiempos/speedup/eficiencia (se crea al ejecutar) |

## Compilación y ejecución

```bash
# Compilar (la opción -fopenmp activa OpenMP)
gcc -O2 -fopenmp suma_paralela.c -o suma_paralela

# Ejecutar (200,000,000 enteros por defecto)
./suma_paralela

# Tamaño de arreglo personalizado
./suma_paralela 500000000
```

El programa imprime una tabla con el tiempo, el speedup y la eficiencia para cada
cantidad de hilos, verifica que la suma sea correcta y escribe `resultados.csv`.

## Gráficas

```bash
pip install matplotlib
python3 generar_graficas.py   # produce grafica_speedup.png y grafica_eficiencia.png
```

> Sustituye los tiempos del bloque `tiempos` en `generar_graficas.py` por los de tu
> propia máquina (columna de `resultados.csv`) para graficar tus números reales.

## Métricas

- **Speedup:** `S(p) = T1 / Tp`
- **Eficiencia:** `E(p) = S(p) / p`
- **Ley de Amdahl:** `S(p) = 1 / ((1 − f) + f/p)`, con límite `1 / (1 − f)`

## Directivas de OpenMP utilizadas

- `#pragma omp parallel for` — reparte el bucle entre los hilos.
- `reduction(+:suma)` — copia privada por hilo y combinación final segura.
- `schedule(static)` — reparto de bloques iguales fijado de antemano.
- `omp_set_num_threads(p)` / `omp_get_wtime()` — control de hilos y medición de tiempo.
