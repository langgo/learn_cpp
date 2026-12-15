import numpy as np

rng = np.random.default_rng(7)
probabilities = np.array([0.0, 0.3, 0.8])
counts = rng.binomial(10, probabilities, size=(4, 3))
print(counts.shape)
print(np.all((counts >= 0) & (counts <= 10)))
print(np.all(counts[:, 0] == 0))
