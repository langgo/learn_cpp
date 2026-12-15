import numpy as np

matrix = np.array([[1, 2, 3], [4, 5, 6]])
offsets = np.array([10, 20])
column = offsets[:, np.newaxis]
print(matrix.shape, column.shape)
print((matrix + column).tolist())
