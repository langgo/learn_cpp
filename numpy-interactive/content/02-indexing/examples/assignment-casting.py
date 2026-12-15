import numpy as np

readings = np.array([1, 2, 3], dtype=np.int32)
readings[0] = 1.8
print(readings.dtype.name)
print(readings.tolist())
