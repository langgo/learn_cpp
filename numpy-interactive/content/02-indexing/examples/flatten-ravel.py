import numpy as np

matrix = np.array([[1, 2, 3], [4, 5, 6]])
flat = matrix.ravel()
print(flat.shape, np.shares_memory(matrix, flat))
flat[0] = 99
print(matrix[0, 0])
