import numpy as np

records = np.array([3, 5, 3])
targets = np.array([3, 7])
matches = np.equal.outer(records, targets)
found = np.logical_or.reduce(matches, axis=1)
counts = np.count_nonzero(matches, axis=0)
print(matches.tolist())
print(found.tolist(), counts.tolist())
