import numpy as np

values = np.zeros((2, 3), dtype=np.int64)
values[:] = [[1], [2]]
print(values.tolist())
try:
    values[:] = [3, 4, 5]
except ValueError:
    print("ValueError")
print(values.shape, values.tolist())
