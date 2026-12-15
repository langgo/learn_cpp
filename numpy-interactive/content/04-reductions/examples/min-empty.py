import numpy as np

values = np.empty((2, 0))
minimum = values.min(axis=0)
print(minimum.shape)
print(minimum.tolist())
print(values.sum(axis=1).tolist())
