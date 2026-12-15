import numpy as np

rng = np.random.default_rng(11)
median = np.array([1.0, 2.0, 5.0])
sigma = np.array([0.1, 0.2, 0.0])
samples = rng.lognormal(mean=np.log(median), sigma=sigma, size=(4, 3))
print(samples.shape)
print(np.round(samples[:, 2], 6).tolist())
