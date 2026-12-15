import numpy as np

rng = np.random.default_rng(7)
low = np.array([-2., 0.])
mode = np.array([0., 0.])
high = np.array([3., 4.])
errors = rng.triangular(low, mode, high, size=(4, 2))
print(errors.shape)
print(bool(np.all((low <= errors) & (errors <= high))))
