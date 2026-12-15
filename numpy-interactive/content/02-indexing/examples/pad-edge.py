import numpy as np

tile = np.array([[1, 2, 3], [4, 5, 6]])
expanded = np.pad(tile, ((1, 0), (0, 1)), mode="edge")
print(expanded.shape)
print(expanded.tolist())
