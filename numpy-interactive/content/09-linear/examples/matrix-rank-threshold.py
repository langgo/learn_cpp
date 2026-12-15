import numpy as np

base = np.diag([8., 1.])
matrices = np.stack((base, 1000 * base))
absolute = np.linalg.matrix_rank(matrices, tol=2)
relative = np.linalg.matrix_rank(matrices, rtol=0.125)
print(absolute.tolist())
print(relative.tolist())
