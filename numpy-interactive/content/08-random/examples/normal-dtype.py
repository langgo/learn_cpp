import numpy as np

rng = np.random.default_rng(7)
standard = rng.standard_normal(4, dtype=np.float32)
shifted = rng.normal(loc=10, scale=2, size=4)

print(standard.shape, standard.dtype)
print(shifted.shape, shifted.dtype)
