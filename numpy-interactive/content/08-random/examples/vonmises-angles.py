import numpy as np

rng = np.random.default_rng(42)
concentration = 0.0
headings = rng.vonmises(mu=0.0, kappa=concentration, size=10000)
print(headings.shape)
print(bool(np.all((headings >= -np.pi) & (headings <= np.pi))))
print(bool(np.mean(np.cos(headings)) > 0.5))
