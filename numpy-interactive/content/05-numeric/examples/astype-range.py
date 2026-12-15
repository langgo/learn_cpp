import numpy as np

readings = np.array([12.9, 8.1, 12.9])
stored = readings.astype(np.int8)
limits = np.iinfo(stored.dtype)

print(stored.dtype)
print(stored.tolist())
print((limits.min, limits.max))
