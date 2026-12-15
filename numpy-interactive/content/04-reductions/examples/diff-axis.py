import numpy as np

readings = np.array([[10, 20], [13, 19], [17, 25]])
changes = np.diff(readings, axis=0)
print(changes.shape)
print(changes.tolist())
