import numpy as np

base = np.array([3, 7])
work = np.tile(base, (3, 1))
base[0] = 9
work[1, 1] = 11
print(work.tolist())
print(base.tolist(), np.shares_memory(base, work))
