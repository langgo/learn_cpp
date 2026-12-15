import numpy as np

rng = np.random.default_rng(7)
inventory = np.array([2, 1, 3])
draws = rng.multivariate_hypergeometric(inventory, nsample=4, size=2)
print(draws.shape)
print(draws.sum(axis=1).tolist())
print(bool(np.all((draws >= 0) & (draws <= inventory))))
