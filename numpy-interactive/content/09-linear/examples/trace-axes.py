import numpy as np

matrices = np.array([[[1, 2], [3, 4]], [[10, 20], [30, 40]]])
default = np.trace(matrices)
per_matrix = np.trace(matrices, offset=0, axis1=-2, axis2=-1)
print(default.tolist(), per_matrix.tolist())
