import numpy as np

readings = np.array([7, 8, 9])
repeated = np.resize(readings, (2, 2))
owned = readings.copy()
owned.resize((2, 2), refcheck=False)
grid = np.pad(readings, (0, 1), constant_values=-1).reshape(2, 2)
print(repeated.tolist())
print(owned.tolist())
print(grid.tolist())
