import numpy as np

single = np.array([[2.0, 0.0], [0.0, 2.0]])
matrices = np.stack((single, single, single))
right_sides = np.arange(6).reshape(3, 2)
columns = right_sides[..., None]
solutions = np.linalg.solve(matrices, columns).squeeze(axis=-1)
print(columns.shape, solutions.shape)
print(solutions.tolist())
