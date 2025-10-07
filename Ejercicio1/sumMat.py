import sys
import numpy as np
import time

if __name__ == "__main__":
        if len(sys.argv) < 3:
                print("Uso: Ejecutable n_filas n_columnas")
                sys.exit()

FILS=int(sys.argv[1])
COLS=int(sys.argv[2])

np.random.seed(5)

matA = np.random.randint(0, 999, size=(FILS, COLS))
matB = np.random.randint(0, 999, size=(FILS, COLS))
matC = np.random.randint(0, 999, size=(FILS, COLS))
matD = np.zeros([FILS,COLS], dtype=int)

t1 = time.time_ns()

for k in range (100):
  for j in range(COLS):
    for i in range(FILS):
      matD[i,j] = matA[i,j]+matB[i,j]+matC[i,j]

t2 = time.time_ns()
segundos = (t2-t1) * 1e-9

print("\n******* Tiempo de la operacion(py): {} segundos\n".format(segundos))

print(matA)
print(matB)
print(matC)
print(matD)
