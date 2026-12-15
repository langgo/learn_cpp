import numpy as np

left = np.array([8, 4, 8, 2])
right = np.array([8, 2, 2, 5])
shared, i, j = np.intersect1d(left, right, return_indices=True)
print(shared.tolist(), i.tolist(), j.tolist())
print(left[i].tolist(), right[j].tolist())
