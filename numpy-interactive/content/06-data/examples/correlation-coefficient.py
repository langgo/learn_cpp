import numpy as np

observations = np.array([[1.0, 2.0], [2.0, 4.0], [3.0, 6.0]])
correlation = np.corrcoef(observations, rowvar=False)
print(correlation.shape)
print(correlation.round(6).tolist())
