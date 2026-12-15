import numpy as np

counts = np.array([250], dtype=np.uint8)
wrapped = counts + 10
wide = counts + np.int16(300)
print(wrapped.dtype.name, wrapped.tolist())
print(wide.dtype.name, wide.tolist())
