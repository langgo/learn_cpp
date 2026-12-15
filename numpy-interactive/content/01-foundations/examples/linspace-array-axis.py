import numpy as np

start = np.array([0, 10])
stop = np.array([6, 22])
points = np.linspace(start, stop, num=3, endpoint=False, axis=1)
print(points.shape)
print(points.tolist())
