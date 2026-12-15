import numpy as np

readings = np.array([-1.8, 1.8])
lower = np.floor(readings)
integers = readings.astype(np.int64)
print(lower.dtype.name, lower.tolist())
print(integers.dtype.name, integers.tolist())
