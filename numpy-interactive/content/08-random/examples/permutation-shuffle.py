import numpy as np

rng = np.random.default_rng(21)
data = np.array([1, 2, 3, 4])
ordered = rng.permutation(data)
print(np.shares_memory(data, ordered))
print(sorted(ordered.tolist()))
