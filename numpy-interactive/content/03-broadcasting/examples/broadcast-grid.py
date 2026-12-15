import numpy as np

starts = np.array([10, 20])[:, np.newaxis]
offsets = np.array([1, 2, 3])
grid = starts + offsets
print(grid.shape)
print(grid.tolist())
