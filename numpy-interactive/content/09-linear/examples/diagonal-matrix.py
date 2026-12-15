import numpy as np

diagonal = np.array([1.0, 1e-10])
matrix = np.diag(diagonal)
print(matrix.shape)
print(matrix.tolist())
print(np.diag(matrix).tolist())
