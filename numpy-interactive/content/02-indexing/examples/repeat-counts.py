import numpy as np

records = np.array([[8, 80], [9, 90], [7, 70]])
counts = np.array([2, 0, 1])
expanded = np.repeat(records, counts, axis=0)
origin = np.repeat(np.arange(records.shape[0]), counts)
print(expanded.shape, expanded.tolist())
print(origin.tolist())
