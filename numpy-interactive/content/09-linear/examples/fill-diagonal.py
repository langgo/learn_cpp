import numpy as np

table = np.zeros((3, 4), dtype=int)
result = np.fill_diagonal(table, [2, 8])
print(table.tolist())
print(result)
