import numpy as np

readings = np.array([1, 2, 3, 4])
passed = readings > 2
readings[2] = 0
kept = readings[passed]
print(passed.tolist())
print(kept.tolist())
