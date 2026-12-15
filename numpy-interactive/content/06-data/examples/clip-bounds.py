import numpy as np

readings = np.array([[2, 9], [4, 5]])
lower = np.array([[3], [7]])
upper = np.array([6, 8])
conflict = np.argwhere(lower > upper)
clipped = np.clip(readings, lower, upper)
print(conflict.tolist())
print(clipped.tolist())
