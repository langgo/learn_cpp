import numpy as np

rng = np.random.default_rng(42)
groups = np.stack([rng.choice(6, size=4, replace=False) for _ in range(3)])
print(groups.shape)
print(all(np.unique(row).size == 4 for row in groups))
