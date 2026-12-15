import numpy as np

matrix = np.diag([2.0, 0.002])
singular_values = np.linalg.svd(matrix, compute_uv=False)
inverse = np.linalg.pinv(matrix, rcond=0.01)
print(singular_values.tolist())
print(np.round(inverse, 6).tolist())
