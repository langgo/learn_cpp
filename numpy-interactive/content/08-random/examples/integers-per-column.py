import numpy as np

rng = np.random.default_rng(17)
low = [5, 10, 20]
high = [6, 12, 23]
draws = rng.integers(low, high, size=(4, 3))
print(draws.shape, draws[:, 0].tolist())
print(np.all((draws >= low) & (draws < high)))
