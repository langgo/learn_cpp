import numpy as np

matrix = np.array([[1, 2, 3], [4, 5, 6]])
offsets = np.array([10, 20, 30])
print(matrix.shape, offsets.shape)
result = matrix + offsets
print(result.tolist())
