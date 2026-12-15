import numpy as np

values = np.array([1, 2, 3, 4], dtype=np.int64)
np.add(values[:-1], values[1:], out=values[1:])
print(values.tolist())
