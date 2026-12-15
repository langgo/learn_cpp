import numpy as np

vectors = np.array([[1, 0], [0, 1], [0, 0]])
normal = np.array([[0], [0], [1]])
crossed = np.linalg.cross(vectors, normal, axis=0)
print(crossed.shape, crossed.tolist())
