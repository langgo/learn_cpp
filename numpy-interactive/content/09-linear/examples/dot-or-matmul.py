import numpy as np

left = np.ones((2, 3, 4), dtype=np.int32)
right = np.ones((2, 4, 5), dtype=np.int32)
batches = left @ right
general = np.dot(left, right)
print(batches.shape)
print(general.shape)
