import numpy as np

scalar = np.array(7)
vector = np.array([7])
matrix = np.array([[7]])
for item in (scalar, vector, matrix):
    print(item.shape, item.ndim, item.size)
