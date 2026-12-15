import numpy as np

thresholds = np.array([10, 20, 20, 40])
queries = np.array([5, 20, 30, 50])
positions = np.searchsorted(thresholds, queries, side="left")

print(queries.tolist())
print(positions.tolist())
