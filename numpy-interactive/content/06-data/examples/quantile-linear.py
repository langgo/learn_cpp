import numpy as np

values = np.array([0.0, 10.0, 20.0, 100.0])
fractions = np.array([0.25, 0.75])
limits = np.quantile(values, fractions, method="linear")
print(limits.tolist())
print(float(np.quantile(values, 0.5, method="linear")))
