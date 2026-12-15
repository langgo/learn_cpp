import numpy as np

coefficients = np.array([[2.0, 1.0], [0.0, 1.0]])
right_sides = np.array([[4.0, 2.0, 6.0], [7.0, 5.0, 3.0]])
solutions = np.linalg.solve(coefficients, right_sides)
print(solutions.shape)
print(solutions.tolist())
print(np.allclose(coefficients @ solutions, right_sides))
