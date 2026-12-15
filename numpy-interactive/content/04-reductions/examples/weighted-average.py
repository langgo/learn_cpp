import numpy as np

values = np.array([[2, 8], [10, 4]])
weights = np.array([1, 3])
means = np.average(values, axis=0, weights=weights)
print(means.shape)
print(means.tolist())
