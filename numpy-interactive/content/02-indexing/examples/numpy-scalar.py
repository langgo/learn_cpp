import numpy as np

values = np.array([1, 2], dtype=np.int64)
picked = values[1]
boxed = np.array(picked)
number = int(values[1])
print(type(picked).__name__, picked.shape)
print(type(boxed).__name__, boxed.shape)
print(type(number).__name__)
