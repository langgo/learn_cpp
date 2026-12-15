import numpy as np

matrix = np.array([[4.0, 2.0], [2.0, 3.0]])
try:
    factor = np.linalg.cholesky(matrix)
except np.linalg.LinAlgError as error:
    print("LinAlgError", error)
else:
    print(factor.round(6).tolist())
    print(np.allclose(factor @ factor.T, matrix))
