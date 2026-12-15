import numpy as np

deliveries = np.array([[12, 8, 12], [7, 15, 9]])

totals = np.sum(deliveries, axis=1)
print(totals.shape)
print(totals.tolist())
