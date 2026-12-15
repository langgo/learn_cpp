import numpy as np

position = np.array([0., 1., 4., 9.])
speed = np.gradient(position, 1.0, edge_order=1)
print(speed.shape, speed.tolist())
