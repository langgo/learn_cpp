import numpy as np

rng = np.random.default_rng(7)
means = np.array([10.0, 20.0])
deviations = np.array([0.0, 3.0])
samples = rng.normal(loc=means, scale=deviations, size=(4, 2))
print(samples.shape)
print(np.all(samples[:, 0] == means[0]))
print(np.square(deviations).tolist())
