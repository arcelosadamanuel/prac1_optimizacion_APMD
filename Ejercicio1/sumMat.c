#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/time.h>

#define crea_matriz(F, C) malloc(F*C*sizeof(int))
#define crea_matriz_con_ceros(F, C) calloc(F,C*sizeof(int))

void inicializarMatrizRandom (int m, int n, int M[m][n]){
    int i,j;
    for (i = 0; i < m; i++) 
    	for (j = 0; j < n; j++) 
            M[i][j] = rand() % 999;
}

void imprimeMat (int cM, int M[][cM], int m, int n){
    int i,j;
    for (i = 0; i<m; i++){
      for (j = 0; j<n; j++){
        printf(" %d ", M[i][j]);
      }
      printf("\n");
    }
}

int main(int argc, char **argv){
    if (argc <3) {
        fprintf(stderr, "Uso: Ejecutable n_filas n_columnas\n");
        return 0;
    }

    int F1=atoi(argv[1]); // Numero de filas
    int C1=atoi(argv[2]); // Numero de columnas

    int i,j,k;

    printf("**** SumMats: Version j,i *********\n");

    // Creacion de las matrices
    typedef int (*Matriz)[C1];
    Matriz A = crea_matriz(F1,C1); //Matriz A
    Matriz B = crea_matriz(F1,C1); //Matriz B
    Matriz C = crea_matriz(F1,C1); //Matriz C
    Matriz D = crea_matriz_con_ceros(F1,C1); //Matriz D

    // Inicializacion de las matrices A, B y C con valores aleatorios
    inicializarMatrizRandom (F1, C1, A);
    inicializarMatrizRandom (F1, C1, B);
    inicializarMatrizRandom (F1, C1, C);

    struct timeval t1, t2;
    double segundos;

    gettimeofday(&t1, NULL);

    for (k=0; k<100; k++)
       for (j=0; j<C1; j++)
          for (i=0; i<F1; i++)
             D[i][j] = A[i][j]+B[i][j]+C[i][j];

    gettimeofday(&t2, NULL);
    segundos = (((t2.tv_usec - t1.tv_usec)/1000000.0f)  + (t2.tv_sec - t1.tv_sec));
    printf("\nTiempo de la operacion (C): %f segundos\n\n", segundos);

imprimeMat(C1, A, 4, 5);
printf("\n");
imprimeMat(C1, B, 4, 5);
printf("\n");
imprimeMat(C1, C, 4, 5);
printf("\n");
imprimeMat(C1, D, 4, 5);

return 0;
}
