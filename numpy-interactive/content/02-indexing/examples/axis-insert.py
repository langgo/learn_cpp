import numpy as np

values = np.array([10, 20, 30])
column = values[:, np.newaxis]
print(values.shape, column.shape)
print(column.tolist())
