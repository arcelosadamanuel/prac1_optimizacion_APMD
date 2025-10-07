#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>

static inline double now_s() {
  struct timeval t; gettimeofday(&t, NULL);
  return t.tv_sec + t.tv_usec * 1e-6;
}

int main(int argc, char **argv){
  if (argc < 3){ fprintf(stderr,"Uso: %s FILS COLS\n", argv[0]); return 1; }
  const int FILS = atoi(argv[1]), COLS = atoi(argv[2]);
  const size_t N = (size_t)FILS * COLS;

  int *A = (int*)malloc(N*sizeof(int));
  int *B = (int*)malloc(N*sizeof(int));
  int *C = (int*)malloc(N*sizeof(int));
  int *D = (int*)malloc(N*sizeof(int));
  if(!A||!B||!C||!D){ perror("malloc"); return 1; }

  srand(5);
  for(size_t t=0;t<N;++t){ A[t]=rand()%999; B[t]=rand()%999; C[t]=rand()%999; }

  double t1 = now_s();
  for(int rep=0; rep<100; ++rep){
    for(int i=0;i<FILS;++i){
      size_t base = (size_t)i*COLS;
      for(int j=0;j<COLS;++j){
        size_t idx = base + j;      // recorrido por filas (mejor localidad)
        D[idx] = A[idx] + B[idx] + C[idx];
      }
    }
  }
  double t2 = now_s();
  printf("******* Tiempo de la operacion (C i-j): %f segundos\n", t2 - t1);

  free(A); free(B); free(C); free(D);
  return 0;
}
