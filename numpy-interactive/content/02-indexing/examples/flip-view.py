import numpy as np

table = np.array([[11, 12, 13], [21, 22, 23]])
flipped = np.flip(table, axis=(0, 1))
print(flipped.shape, flipped.tolist())
flipped[0, 0] = -1
print(table.tolist())
