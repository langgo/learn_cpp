import numpy as np

values = np.array([[1, 2, 3], [4, 5, 6]])
position = 1
result = np.insert(values, position, [90, 80], axis=1)
print(result.shape, result.tolist())
