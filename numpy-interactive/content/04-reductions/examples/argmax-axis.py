import numpy as np

deliveries = np.array([[12, 8, 12], [7, 15, 9]])

peak_days = np.argmax(deliveries, axis=1, keepdims=True)
print(peak_days.shape)
print(peak_days.tolist())
