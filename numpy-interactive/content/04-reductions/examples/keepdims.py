import numpy as np

deliveries = np.array([[12, 8, 12], [7, 15, 9]])

station_means = np.mean(deliveries, axis=1, keepdims=True)
print(station_means.shape)
deviations = deliveries - station_means
print(deviations.round(2).tolist())
