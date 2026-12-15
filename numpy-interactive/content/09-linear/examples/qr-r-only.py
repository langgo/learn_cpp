import numpy as np

a = np.array([[1., 1.], [1., 0.], [0., 1.]])
factor = np.linalg.qr(a, mode="r")
_, selected = factor
print(factor.shape, selected.shape)
print(bool(np.allclose(factor.T @ factor, a.T @ a)))
