import numpy as np

rng = np.random.default_rng(10)
average_wait = np.array([0.25, 4.0])
samples = rng.exponential(scale=average_wait, size=(3, 2))
print(samples.shape)
print(bool(np.all(samples >= 0)))
