import numpy as np

rng = np.random.default_rng(12)
scale = np.array([0., 0.75, 0.])
result = rng.gamma(shape=2.0, scale=scale)
print(result.shape)
print(bool(np.all(result >= 0)))
print(result[..., [0, 2]].tolist())
