import numpy as np

events = np.array([7, 2, 7, 4, 2, 9])
blocked = [4, 9]
result = np.setdiff1d(events, blocked)
print(result.tolist())
print(np.union1d(events, blocked).tolist())
