import numpy as np

table = np.arange(6, dtype=np.int32).reshape(2, 3)
view = table.T
packed = np.ascontiguousarray(view)
print(packed.flags.c_contiguous)
print(np.shares_memory(view, packed))
print(packed.tolist())
