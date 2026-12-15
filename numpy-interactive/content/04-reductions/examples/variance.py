import numpy as np

values = np.array([1.0, 3.0])
adjustment = 0
variance = np.var(values, ddof=adjustment)
spread = np.std(values, ddof=adjustment)
print(float(variance))
print(np.isclose(variance, spread**2))
