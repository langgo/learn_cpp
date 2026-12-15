import numpy as np

table = np.array([[1, 2, 3], [4, 5, 6]])
row = np.array([7, 8, 9])
result = np.append(table, row[None, :], axis=0)
print(result.shape, result.tolist())
