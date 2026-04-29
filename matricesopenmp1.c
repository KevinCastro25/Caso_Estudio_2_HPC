#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <omp.h>

// Función para crear una matriz dinámica nxn
int** crearMatriz(int n) {
    int** matriz = (int**) malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        matriz[i] = (int*) malloc(n * sizeof(int));
    }
    return matriz;
}

// Llenar matriz con números aleatorios
void llenarMatriz(int** matriz, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            matriz[i][j] = rand() % 101;
        }
    }
}

// Función para liberar memoria
void liberarMatriz(int** matriz, int n) {
    for (int i = 0; i < n; i++) {
        free(matriz[i]);
    }
    free(matriz);
}

// Multiplicación de matrices con OpenMP
void multiplicarMatrices(int** A, int** B, int** C, int n) {
    #pragma omp parallel for collapse(2)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            C[i][j] = 0;
            for (int k = 0; k < n; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Uso: %s <tamano de matriz>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n <= 0) {
        printf("El tamano de la matriz debe ser un numero positivo.\n");
        return 1;
    }

    // Mostrar número de hilos que usará OpenMP (va a stderr para no
    // contaminar la salida del tiempo que se redirige con >>)
    #pragma omp parallel
    {
        #pragma omp single
        fprintf(stderr, "OpenMP: usando %d hilos\n", omp_get_num_threads());
    }

    // Inicializar semilla para números aleatorios
    srand(time(NULL));

    // Crear matrices
    int** A = crearMatriz(n);
    int** B = crearMatriz(n);
    int** C = crearMatriz(n);

    // Llenar matrices A y B
    llenarMatriz(A, n);
    llenarMatriz(B, n);

    // Medir tiempo de wall clock
    struct timespec start_wall, end_wall;
    clock_gettime(CLOCK_MONOTONIC, &start_wall);

    multiplicarMatrices(A, B, C, n);

    clock_gettime(CLOCK_MONOTONIC, &end_wall);

    double wall_time = (end_wall.tv_sec - start_wall.tv_sec) +
                      (end_wall.tv_nsec - start_wall.tv_nsec) / 1e9;

    // Liberar memoria
    liberarMatriz(A, n);
    liberarMatriz(B, n);
    liberarMatriz(C, n);

    // Salida: solo el tiempo (igual que el secuencial)
    printf("%.6f\n", wall_time);

    return 0;
}