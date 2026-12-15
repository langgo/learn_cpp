import numpy as np

values = np.array([1, 2, 4], dtype=np.int16)
average = values.mean()
print(average.dtype.name)
print(round(float(average), 3))
