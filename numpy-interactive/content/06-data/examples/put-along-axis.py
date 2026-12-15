import numpy as np

table = np.zeros((2, 3), dtype=int)
positions = np.array([[2], [0]])
np.put_along_axis(table, positions, [9], axis=1)
print(table.tolist())
