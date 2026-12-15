import numpy as np

tables = np.array([[[2., 0.], [0., 4.]], [[1., 0.], [0., 2.]]])
try:
    inverse = np.linalg.inv(tables)
except np.linalg.LinAlgError as error:
    print(type(error).__name__)
else:
    print(inverse.shape)
    print(inverse.tolist())
    print(np.isfinite(inverse).all(axis=(-2, -1)).tolist())
