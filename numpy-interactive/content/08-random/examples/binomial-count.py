import numpy as np

rng = np.random.default_rng(42)
probability = 0.25
counts = rng.binomial(n=8, p=probability, size=100)
print(counts.shape)
print(np.all((counts >= 0) & (counts <= 8)))
print(8 * probability)
