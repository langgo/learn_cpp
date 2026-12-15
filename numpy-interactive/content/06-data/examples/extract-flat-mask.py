import numpy as np

readings = np.array([[10, 11, 12], [20, 21, 22]])
valid = np.array([[False, True, True], [False, True, False]])
by_channel = readings.T
selected = np.extract(valid.T, by_channel)
print(selected.shape, selected.tolist())
