import numpy as np

rng = np.random.default_rng(2026)
trials = rng.geometric(1.0, size=4)
print(trials.tolist())
print((trials - 1).tolist())
