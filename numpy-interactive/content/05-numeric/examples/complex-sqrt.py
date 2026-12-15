import numpy as np

values = np.array([-1, 0, 4], dtype=np.float64)
with np.errstate(invalid="ignore"):
    roots = np.sqrt(values)
print(roots.dtype.name)
print(roots.tolist())
