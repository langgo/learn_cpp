import numpy as np

rng = np.random.default_rng(3)
trials = np.array([3, 5])
probabilities = np.array([[1., 0., 0.], [.4, .6, 0.]])
counts = rng.multinomial(trials, probabilities)
print(counts.shape, counts.sum(axis=1).tolist())
print(counts[0].tolist(), counts[:, 2].tolist())
