import numpy as np

readings = np.array([[2, 8, 9], [1, 4, 5], [7, 6, 4]])
hit = readings >= 7
positions = hit.argmax(axis=1)
exists = hit.any(axis=1)
print(positions.tolist())
print(exists.tolist())
