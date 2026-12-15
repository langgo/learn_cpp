import numpy as np

base = np.array([2, 5], dtype=np.int64)
reciprocal = np.float_power(base, -1)
print(reciprocal.dtype, reciprocal.tolist())
