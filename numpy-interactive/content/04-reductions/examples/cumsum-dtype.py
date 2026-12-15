import numpy as np

values = np.array([250, 10, 3], dtype=np.uint8)
totals = np.cumsum(values, dtype=np.uint16)
print(totals.dtype.name)
print(totals.tolist())
