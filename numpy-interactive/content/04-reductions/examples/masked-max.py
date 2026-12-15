import numpy as np

readings = np.array([[-5, -2], [7, 3]])
valid = np.array([[True, True], [False, False]])
result = np.max(readings, axis=1, where=valid, initial=-9)
print(result.tolist())
