import numpy as np

small = 1e-10
coefficients = np.diag([1.0, small])
right_side = np.array([1.0, small])
guess = np.array([1.0, 0.0])
solution = np.linalg.solve(coefficients, right_side)
condition = np.linalg.cond(coefficients)
print(np.allclose(coefficients @ guess, right_side))
print(np.allclose(guess, solution))
print(float(condition))
