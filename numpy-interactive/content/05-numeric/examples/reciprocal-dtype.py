import numpy as np

values = np.array([-4, -1, 1, 2], dtype=np.int16)
inverse = np.reciprocal(values)
print(inverse.dtype.name, inverse.tolist())
