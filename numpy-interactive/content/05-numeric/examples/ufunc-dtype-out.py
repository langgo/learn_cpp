import numpy as np

sample = np.array([2**24], dtype=np.float32)
increment = np.float32(1)
wide = np.empty(1, dtype=np.float64)
narrow = np.empty(1, dtype=np.float32)

by_input = np.add(sample, increment, out=wide)
print(by_input.dtype, int(by_input[0]))
calc_type = np.float64
np.add(sample, increment, dtype=calc_type, out=wide)
np.add(sample, increment, dtype=calc_type, out=narrow)
print(int(wide[0]), int(narrow[0]))
