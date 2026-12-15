import numpy as np

readings = np.array([12, -2, 7, -1])
low = readings < 0
copy = readings[low]
copy[:] = 0
print(readings.tolist())
print(copy.tolist())
