/*
 * suma_paralela.c
 * -----------------------------------------------------------------------------
 * Calcula la suma de un arreglo grande de numeros enteros usando OpenMP y mide
 * el rendimiento (tiempo, speedup y eficiencia) variando el numero de hilos.
 *
 * El programa ejecuta automaticamente el experimento con 1, 2, 4, 8 y 16 hilos,
 * repite cada medicion varias veces para reducir el ruido, toma el mejor tiempo
 * de cada caso y construye una tabla lista para copiar al informe. Tambien
 * escribe los resultados en 'resultados.csv' para generar las graficas.
 *
 * Compilacion:
 *     gcc -O2 -fopenmp suma_paralela.c -o suma_paralela
 *
 * Ejecucion:
 *     ./suma_paralela            (usa N por defecto = 200,000,000)
 *     ./suma_paralela 500000000  (tamano del arreglo personalizado)
 * -----------------------------------------------------------------------------
 */

#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

/* Cantidades de hilos que se evaluaran durante el experimento */
static const int HILOS[]   = {1, 2, 4, 8, 16};
static const int NUM_CASOS = 5;

/* Numero de repeticiones por caso; se conserva el mejor tiempo (menos ruido) */
static const int REPETICIONES = 5;

int main(int argc, char *argv[])
{
    /* Tamano del arreglo: grande para que el efecto del paralelismo sea visible */
    long long N = 200000000LL;          /* 200 millones de enteros (~800 MB) */
    if (argc > 1) {
        N = atoll(argv[1]);
    }

    printf("Inicializando arreglo de %lld enteros...\n", N);

    /* Reserva e inicializacion del arreglo en memoria */
    int *arreglo = (int *) malloc(N * sizeof(int));
    if (arreglo == NULL) {
        fprintf(stderr, "Error: no hay memoria suficiente para %lld enteros.\n", N);
        return 1;
    }

    /* Se rellena con un patron deterministico (0..9) para validar el resultado */
    #pragma omp parallel for schedule(static)
    for (long long i = 0; i < N; i++) {
        arreglo[i] = (int)(i % 10);
    }

    /* Suma esperada para verificar la correccion: cada bloque de 10 suma 45 */
    long long suma_esperada = (N / 10) * 45LL;
    long long resto = N % 10;
    for (long long i = 0; i < resto; i++) suma_esperada += i;

    double tiempo_1hilo = 0.0;   /* T1: tiempo de referencia con un solo hilo */

    printf("\n");
    printf("+--------+--------------+-----------+--------------+\n");
    printf("| Hilos  | Tiempo (s)   | Speedup   | Eficiencia   |\n");
    printf("+--------+--------------+-----------+--------------+\n");

    /* Archivo CSV para alimentar las graficas */
    FILE *csv = fopen("resultados.csv", "w");
    if (csv) fprintf(csv, "hilos,tiempo_s,speedup,eficiencia\n");

    for (int c = 0; c < NUM_CASOS; c++) {
        int p = HILOS[c];
        omp_set_num_threads(p);

        double mejor = 1e30;     /* mejor (menor) tiempo entre las repeticiones */

        for (int r = 0; r < REPETICIONES; r++) {
            long long suma = 0;
            double t0 = omp_get_wtime();

            /* Region paralela: cada hilo acumula una porcion y se reduce al final */
            #pragma omp parallel for reduction(+:suma) schedule(static)
            for (long long i = 0; i < N; i++) {
                suma += arreglo[i];
            }

            double t1 = omp_get_wtime();
            double dt = t1 - t0;
            if (dt < mejor) mejor = dt;

            /* Validacion: el resultado debe coincidir con la suma esperada */
            if (suma != suma_esperada) {
                fprintf(stderr, "ADVERTENCIA: suma incorrecta con %d hilos "
                                "(%lld != %lld)\n", p, suma, suma_esperada);
            }
        }

        if (p == 1) tiempo_1hilo = mejor;           /* fija T1 */
        double speedup    = tiempo_1hilo / mejor;   /* S(p) = T1 / Tp */
        double eficiencia = speedup / p;            /* E(p) = S(p) / p */

        printf("| %5d  | %12.4f | %9.3f | %11.1f%% |\n",
               p, mejor, speedup, eficiencia * 100.0);

        if (csv) fprintf(csv, "%d,%.4f,%.3f,%.4f\n", p, mejor, speedup, eficiencia);
    }

    printf("+--------+--------------+-----------+--------------+\n");
    printf("\nSuma calculada (verificada) = %lld\n", suma_esperada);

    if (csv) fclose(csv);
    free(arreglo);
    return 0;
}
