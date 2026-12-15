import numpy as np

values = np.array([2., np.nan, 1., np.nan, 2.])
keys, counts = np.unique(values, equal_nan=True, return_counts=True)
print(int(keys.size))
print(counts[np.isnan(keys)].tolist())
