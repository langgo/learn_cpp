import numpy as np

observations = np.array([[1.0, 2.0], [2.0, 4.0], [3.0, 6.0]])
covariance = np.cov(observations, rowvar=False, ddof=1)
print(covariance.shape)
print(covariance.round(6).tolist())
