import numpy as np

core = np.array([[1, 2], [3, 4]])
right = np.array([[10], [20]])
bottom = np.array([30, 40])
table = np.block([[core, right], [bottom, 90]])
print(table.shape, table.tolist())
