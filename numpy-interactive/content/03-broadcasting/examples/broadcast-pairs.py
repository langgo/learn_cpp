import numpy as np

values = np.array([1, 2, 3])
offsets = np.array([[10], [20]])
pairs = np.broadcast(offsets, values)
print(pairs.shape)
print(tuple(map(int, next(pairs))))
pairs.reset()
print(tuple(map(int, next(pairs))))
