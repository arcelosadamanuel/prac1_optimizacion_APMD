import sys
import time
import numpy as np

def imprimeMat(M, m, n):
	print(M[:m, :n])

if __name__ == "__main__":
	if len(sys.argv) < 4:
		print("Uso: Ejecutable n_filas(A) n_columnas(A) n_columnas(B)")
		sys.exit()

	F1 = int(sys.argv[1])
	C1 = int(sys.argv[2])
	C2 = int(sys.argv[3])
	F2 = C1
	np.set_printoptions(formatter={'float': "{: 0.6f}".format})

	print("**** MatMult: Version python con numpy *********")

	np.random.seed(5)
	A = 0.0 + np.random.randint(0, 999, size=(F1, C1))
	B = 0.0 + np.random.randint(0, 999, size=(F2, C2))

	t = time.time_ns()

	C = np.matmul(A, B)

	t2 = time.time_ns()
	segundos = (t2-t) * 1e-9

	print("\nValores de la matriz A")
	imprimeMat(A, 4, 5)
	print("\nValores de la matriz B")
	imprimeMat(B, 5, 3)
	print("\nValores de la matriz Resultado")
	imprimeMat(C, 4, 3)

	print("\n******* Tiempo empleado en la operacion (numpy): {} segundos\n".format(segundos))
