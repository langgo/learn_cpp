import numpy as np

rng = np.random.default_rng(12)
trials = np.array([0, 4, 2])
probabilities = np.array([[1., 0.], [0.5, 0.5], [0., 1.]])
counts = rng.multinomial(trials, probabilities, size=(2, 3))
print(counts.shape)
print(counts.sum(axis=-1).tolist())
