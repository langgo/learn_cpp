import numpy as np

deliveries = np.array([[12, 8, 12], [7, 15, 9]])

target = np.maximum(deliveries, 10)
print(target.shape)
print(target.tolist())
