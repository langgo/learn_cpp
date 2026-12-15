import numpy as np

x = np.array([120, 120], dtype=np.int8)
automatic = x.sum()
narrow = x.sum(dtype=np.int8)
print(int(automatic), automatic.dtype == np.dtype(np.intp))
print(int(narrow), narrow.dtype.name)
