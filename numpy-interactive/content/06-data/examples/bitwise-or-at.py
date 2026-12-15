import numpy as np

flags = np.array([8, 0], dtype=np.uint8)
indices = np.array([0, 1, 0])
updates = np.array([1, 4, 2], dtype=np.uint8)
np.bitwise_or.at(flags, indices, updates)
print(flags.tolist())
