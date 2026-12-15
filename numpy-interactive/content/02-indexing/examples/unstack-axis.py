import numpy as np

data = np.arange(1, 13).reshape(2, 3, 2)
axis = 1
parts = np.unstack(data, axis=axis)
print(len(parts), parts[0].shape, parts[0].tolist())
print(bool(np.array_equal(np.stack(parts, axis=axis), data)))
