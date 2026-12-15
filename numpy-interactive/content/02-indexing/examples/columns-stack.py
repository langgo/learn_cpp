import numpy as np

table = np.array([[4, 8], [3, 6], [5, 10]])
label = np.array([0, 1, 1])
result = np.column_stack((table, label))
print(result.shape, result.tolist())
