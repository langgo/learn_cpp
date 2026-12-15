import numpy as np

values = np.arange(1, 7)
grid = values.reshape(2, 3)
print(grid.shape)
print(grid.tolist())
print(np.shares_memory(values, grid))
