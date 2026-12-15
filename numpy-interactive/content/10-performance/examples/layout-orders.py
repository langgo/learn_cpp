import numpy as np

table = np.array([[1, 2, 3], [4, 5, 6]])
flattened = table.ravel(order="C")
print(flattened.tolist())
