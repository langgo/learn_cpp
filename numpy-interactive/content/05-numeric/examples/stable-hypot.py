import numpy as np

dx = np.array([3.0, 3e200])
dy = np.array([4.0, 4e200])

with np.errstate(over="ignore"):
    lengths = np.hypot(dx, dy)

print(np.isfinite(lengths).tolist())
print(np.allclose(lengths, [5.0, 5e200], rtol=1e-12, atol=0))
