import numpy as np

left = np.array([np.nan, 3.0, np.nan])
right = np.array([2.0, np.nan, np.nan])
strict = np.maximum(left, right)
fallback = np.fmax(left, right)

print(strict.tolist())
print(fallback.tolist())
