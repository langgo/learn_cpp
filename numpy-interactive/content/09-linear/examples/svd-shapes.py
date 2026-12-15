import numpy as np

matrix = np.array([[3.0, 0.0], [0.0, 2.0], [0.0, 0.0]])
use_full = False
left, singular_values, right_h = np.linalg.svd(matrix, full_matrices=use_full)
shared = singular_values.size
rebuilt = (left[:, :shared] * singular_values) @ right_h[:shared, :]

print(left.shape, singular_values.shape, right_h.shape)
print(singular_values.tolist())
print(np.allclose(rebuilt, matrix))
