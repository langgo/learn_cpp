import numpy as np

readings = (3, 0, 5)
parameters = (1, 1, 5)
weights = (5,)
print(np.broadcast_shapes(readings, parameters, weights))
