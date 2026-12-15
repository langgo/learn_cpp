import numpy as np

values = np.array([31, 30, 25, 20, 15, 10, 9])
bins = np.array([30, 20, 10])
groups = np.digitize(values, bins, right=True)
print(groups.tolist())
