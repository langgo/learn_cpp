import numpy as np

source = np.array([1, 2, 3], dtype=np.int64)
ready = np.asarray(source, dtype=np.int64)
print(ready.dtype.name)
print(np.shares_memory(source, ready))
