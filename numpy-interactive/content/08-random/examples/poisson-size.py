import numpy as np

rng = np.random.default_rng(13)
expected = np.array([0.0, 3.0])
single = rng.poisson(expected)
repeated = rng.poisson(expected, size=(4, 2))
print(single.shape, repeated.shape)
print(bool(single[0] == 0), bool(np.all(repeated[:, 0] == 0)))
