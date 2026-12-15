import numpy as np

errors = np.array([[[3., 0.], [0., 4.]], [[0., 0.], [5., 12.]]])
magnitudes = np.linalg.norm(errors, ord="fro", axis=(-2, -1))
print(magnitudes.shape)
print(magnitudes.tolist())
print((magnitudes > 4.5).tolist())
