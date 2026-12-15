import numpy as np

coefficients = np.diag([1., 2., 4., 8.]).reshape(4, 2, 2)
readings = np.array([[3., 4., 8., 16.], [8., 4., 4., 8.]])
inverse = np.linalg.tensorinv(coefficients, ind=1)
tables = np.tensordot(readings, inverse, axes=(1, 2))
print(inverse.shape)
print(tables.tolist())
