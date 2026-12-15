import numpy as np

values = np.array([-1, 0, 1, 2, 3, 4, 5])
boundaries = np.array([0, 2, 4])
counts, edges = np.histogram(values, bins=boundaries)
print(counts.tolist())
print(int(counts.sum()), values.size)
