import numpy as np

table = np.array([[9, 0, 8], [0, 10, 0]])
rows, columns = np.nonzero(table >= 8)
print(rows.tolist(), columns.tolist())
print(table[rows, columns].tolist())
