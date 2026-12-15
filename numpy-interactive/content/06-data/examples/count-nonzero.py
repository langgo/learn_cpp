import numpy as np

values = np.array([[2, np.nan, 8], [4, np.nan, np.nan]])
valid = ~np.isnan(values)
counts = np.count_nonzero(valid, axis=0)
print(valid.tolist())
print(counts.tolist())
