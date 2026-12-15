import numpy as np

values = np.array([3, 5, 7, 11])
edges = np.array([0, 2, 2, 4])
direct = np.add.reduceat(values, edges[:-1])
prefix = np.concatenate(([0], np.cumsum(values)))
totals = np.diff(prefix[edges])
print(direct.tolist())
print(totals.tolist())
