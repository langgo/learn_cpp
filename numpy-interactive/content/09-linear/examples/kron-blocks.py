import numpy as np

weights = np.array([[1, 0, 2], [0, 3, 1]])
tile = np.array([[1, 2], [3, 4]])
result = np.kron(weights, tile)
print(result.shape)
print(result.tolist())
