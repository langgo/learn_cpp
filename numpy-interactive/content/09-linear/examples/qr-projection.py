import numpy as np

design = np.array([[1., 0.], [1., 0.], [0., 1.]])
observed = np.array([2., 4., 9.])
mode = "reduced"
basis, triangular = np.linalg.qr(design, mode=mode)
projected = basis @ (basis.T @ observed)
print(basis.shape, triangular.shape)
print(projected.round(6).tolist())
