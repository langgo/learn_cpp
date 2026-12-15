import numpy as np

rng = np.random.default_rng(12)
candidates = np.array([10, 20, 30])
selected = rng.choice(candidates, size=4, p=[0, 0, 1])
print(selected.tolist())
