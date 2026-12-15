import numpy as np

rng = np.random.default_rng(7)
trials = 10
probabilities = np.array([0.2, 0.3, 0.5])
counts = rng.multinomial(trials, probabilities, size=4)
print(counts.shape)
print(counts.sum(axis=1).tolist())
