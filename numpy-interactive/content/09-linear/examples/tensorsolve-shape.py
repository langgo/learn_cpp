import numpy as np

coefficients = np.diag([1., 2., 4., 8.]).reshape(2, 2, 2, 2)
readings = np.array([[1., 4.], [12., 32.]])
result = np.linalg.tensorsolve(coefficients, readings)
print(result.shape, result.tolist())
print(bool(np.allclose(np.tensordot(coefficients, result, axes=2), readings)))
