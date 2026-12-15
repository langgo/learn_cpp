import numpy as np

table = np.array([[1, 2, 3], [4, 5, 6]])
by_rows = table.reshape(3, 2, order="C")
by_columns = table.reshape(3, 2, order="F")
print(by_rows.tolist())
print(by_columns.tolist())
print(table.T.tolist())
