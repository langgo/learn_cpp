import numpy as np

table = np.array([[5, 1, 7], [2, 9, 3]])
rows = table[np.array([True, False])]
cells = table[table > 4]
print(rows.shape, rows.tolist())
print(cells.shape, cells.tolist())
