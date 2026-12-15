import numpy as np

table = np.array([[1, 2], [3, 4]])
border = np.pad(table, ((1, 0), (0, 2)), mode="constant", constant_values=-1)
print(border.shape)
print(border.tolist())
print(border[1, 0])
