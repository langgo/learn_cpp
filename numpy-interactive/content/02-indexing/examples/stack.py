import numpy as np

morning = np.array([1, 2, 3])
evening = np.array([4, 5, 6])
batches = np.stack((morning, evening), axis=0)
print(batches.shape)
print(batches.tolist())
