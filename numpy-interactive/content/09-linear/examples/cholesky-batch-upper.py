import numpy as np

matrices = np.array([[[4.,2.],[2.,5.]], [[9.,3.],[3.,2.]]])
use_upper = True
factor = np.linalg.cholesky(matrices, upper=use_upper)
per_matrix_t = factor.swapaxes(-1, -2)
if use_upper:
    rebuilt = per_matrix_t @ factor
else:
    rebuilt = factor @ per_matrix_t

print(factor.shape)
print(factor[0].tolist())
print(bool(np.allclose(rebuilt, matrices)))
