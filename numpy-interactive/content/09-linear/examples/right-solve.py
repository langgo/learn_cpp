import numpy as np

coefficients = np.array([[2.0, 1.0], [0.0, 1.0]])
targets = np.array([[4.0, 7.0], [2.0, 5.0], [6.0, 3.0]])
solutions = np.linalg.solve(coefficients.T, targets.T).T
print(solutions.shape)
print(solutions.tolist())
print(np.allclose(solutions @ coefficients, targets))
