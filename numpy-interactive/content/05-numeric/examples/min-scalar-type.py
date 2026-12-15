import numpy as np

counts = np.array([4, 255, 0], dtype=np.int64)
target = np.min_scalar_type(int(counts.max()))
print(target.name, counts.astype(target).tolist())
print(np.min_scalar_type(counts).name)
