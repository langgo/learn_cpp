import numpy as np

flags = np.array([[10, 14], [4, 8], [5, 3]], dtype=np.uint8)
valid = np.array([[True, True], [True, True], [False, False]])
common = np.bitwise_and.reduce(flags, axis=1, where=valid)
marked = (common & 0b1000) != 0
print(common.dtype, common.tolist())
print((valid.any(axis=1) & marked).tolist())
