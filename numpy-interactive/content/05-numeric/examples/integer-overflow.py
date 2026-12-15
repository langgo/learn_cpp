import numpy as np

readings = np.array([120, 8, 12], dtype=np.int8)
corrected = readings.astype(np.int16) + 10

print(corrected.dtype)
print(corrected.tolist())
