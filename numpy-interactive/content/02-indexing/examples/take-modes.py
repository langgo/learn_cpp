import numpy as np

levels = np.array([10, 20, 30])
positions = [-1, 3]
values = np.take(levels, positions, mode="wrap")
print(values.tolist())
