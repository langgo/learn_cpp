import numpy as np

scores = np.array([1000.0, 1001.0])
with np.errstate(over="ignore", invalid="ignore"):
    weights = np.exp(scores - scores.max())
    probabilities = weights / weights.sum()
print(np.isfinite(probabilities).tolist())
print(probabilities.round(6).tolist())
