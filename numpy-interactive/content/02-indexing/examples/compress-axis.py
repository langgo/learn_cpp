import numpy as np

readings = np.array([[11, 12, 13, 14], [21, 22, 23, 24]])
known = np.array([True, False])
chosen = np.compress(known, readings, axis=1)
keep = np.ones(readings.shape[1], dtype=bool)
keep[:known.size] = known
complete = np.compress(keep, readings, axis=1)
print(chosen.shape, chosen.tolist())
print(complete.shape, complete.tolist())
