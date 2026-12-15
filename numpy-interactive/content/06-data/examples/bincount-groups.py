import numpy as np

group = np.array([0, 2, 0, 2])
amounts = np.array([5, 7, 9, 1])
count = np.bincount(group, minlength=4)
totals = np.bincount(group, weights=amounts, minlength=4)
print(count.tolist())
print(totals.tolist())
