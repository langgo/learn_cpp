import numpy as np

values = np.array([[12, 15, 13], [11, 14, 16]])
print(values[1, 2])
column = values[:, 1]
print(column.shape, column.tolist())
