import numpy as np

readings = np.array([1, 2, 3], dtype=np.int32)
try:
    updated = readings + 0.5
except TypeError as error:
    print("TypeError", error)
else:
    print(updated.dtype.name, updated.tolist())
    print(readings.tolist())
