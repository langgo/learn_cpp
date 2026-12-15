import numpy as np

group_ids = np.array([0, 0, 2])
amounts = np.array([5, 5, 9])
totals = np.zeros(3, dtype=np.int64)
np.add.at(totals, group_ids, amounts)

indexed = np.zeros_like(totals)
indexed[group_ids] += amounts

print(totals.tolist())
print(indexed.tolist())
