import numpy as np

rows, cols = np.indices((2, 3), dtype=np.int16, sparse=True)
dense = np.indices((2, 3), dtype=np.int16)
y, x = np.broadcast_arrays(rows, cols)
field_axis = -1
pairs = np.stack((y, x), axis=field_axis)
print(rows.shape, cols.shape, rows.size + cols.size)
print(dense.shape, dense.size)
print(pairs.shape, pairs.tolist())
