/* ******************************************************
 *  Programa de multiplicacion de matrices: Version ijk
 *
 * EJECUCION:  ./ejecutable [dimension_matrices]
 *******************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <sys/time.h>

#define crea_matriz(F, C) malloc(F*C*sizeof(float))
#define crea_matriz_con_ceros(F, C) calloc(F,C*sizeof(float))

/* Inicializa las matrices en forma generica */

void inicializarMatrizRandom (int m, int n, float M[m][n]){
    int i,j;
    for (i = 0; i < m; i++)
        for (j = 0; j < n; j++)
            M[i][j] = rand() % 1000;
}

/* Multiplica las matrices AxB dejando el resultado en C */

void Mult(int fA, int cA, int cB, float A[][cA], float B[][cB], float C[][cB]) {
     float acum;
     int i,j,k;
     int cC = cB; // numero de columnas de C == columnas de B

     for (i=0; i<fA; i++)
        for (j=0; j<cB; j++) {
          acum = 0;
          for (k=0; k<cA; k++)
               acum += A[i][k] * B[k][j]; // A(i,k)*B(k,j)
          C[i][j] = acum; // C(i,j)
        }
}

/** Imprime los n primeros elementos de las m primeras filas de la matriz M por pantalla
 *  cM es el numero de columnas de la matriz **/

void imprimeMat (int cM, float M[][cM], int m, int n){
    int i,j;
    for (i = 0; i<m; i++){
      for (j = 0; j<n; j++){
        printf(" %4f ", M[i][j]);
      }
      printf("\n");
    }
}


int main(int argc, char **argv){
    if (argc <4) {
	printf("Uso: Ejecutable n_filas(A) n_columnas(A) n_columnas(B)\n");
	return(0);
    }
  
    int F1=atoi(argv[1]); // Numero de filas de A
    int C1=atoi(argv[2]); // Numero de columnas de A
    int C2=atoi(argv[3]); // Numero de columnas de B
    int F2=C1;		  // Numero de filas de B == numero de columnas de A
  
    printf("**** MatMult: Version i,j,k *********\n");

    typedef float (*Matriz)[C1];
// Creacion de las matrices
    Matriz A = crea_matriz(F1,C1); //Matriz A
    Matriz B = crea_matriz(F2,C2); //Matriz B
    Matriz C = crea_matriz_con_ceros(F1,C2); //Matriz C

// Inicializacion de las matrices A y B con valores aleatorios

    inicializarMatrizRandom (F1, C1, A);
    inicializarMatrizRandom (F2, C2, B);
    
    int i,j,k, m;
    float acum;
    
    struct timeval t, t2;
    double segundos;
    
    // Multiplicacion de A por B, almacenando el resultado en C
  
    gettimeofday(&t, NULL);
    Mult(F1, C1, C2, A, B, C);
    gettimeofday(&t2, NULL);
    segundos = (((t2.tv_usec - t.tv_usec)/1000000.0f)  + (t2.tv_sec - t.tv_sec));

    printf("\nValores de la matriz A\n");
    imprimeMat(C1, A, 4, 5);
    printf("\nValores de la matriz B\n");
    imprimeMat(C2, B, 5, 3);
    printf("\nValores de la matriz C\n");
    imprimeMat(C2, C, 4, 3);
    
    printf("\nTiempo empleado en la operacion (C-ijk): %f segundos\n\n", segundos);

    return(0);    
}
