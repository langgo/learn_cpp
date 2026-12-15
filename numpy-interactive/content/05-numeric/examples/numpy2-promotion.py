import numpy as np

readings = np.array([12, 8, 12], dtype=np.float32)
result = readings + 0.5

print(result.dtype)
print(result.tolist())
