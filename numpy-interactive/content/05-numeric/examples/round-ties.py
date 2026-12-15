import numpy as np

values = np.array([-2.5, -1.5, 1.5, 2.5], dtype=np.float64)
rounded = np.rint(values)
print(rounded.dtype.name, rounded.tolist())
print(rounded.astype(np.int64).tolist())
