import numpy as np

morning = np.array([[1, 2, 3]])
evening = np.array([[4, 5, 6]])
combined = np.concatenate((morning, evening), axis=0)
print(combined.shape)
print(combined.tolist())
