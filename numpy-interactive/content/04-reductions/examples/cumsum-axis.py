import numpy as np

deliveries = np.array([[12, 8, 12], [7, 15, 9]])

cumulative = np.cumsum(deliveries, axis=1)
print(cumulative.shape)
print(cumulative.tolist())
