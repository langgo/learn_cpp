import numpy as np

values = np.array([24, 1023], dtype=np.uint16)
print(bool(np.isdtype(values.dtype, "signed integer")))
print(bool(np.isdtype(values.dtype, "integral")))
