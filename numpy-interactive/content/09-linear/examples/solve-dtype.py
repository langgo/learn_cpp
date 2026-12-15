import numpy as np

matrix = np.array([[2, 0], [0, 4]], dtype=np.int64)
rhs = np.array([3, 8], dtype=np.int64)
solution = np.linalg.solve(matrix, rhs)

print(solution.dtype, solution.tolist())
print(np.allclose(matrix @ solution, rhs))
