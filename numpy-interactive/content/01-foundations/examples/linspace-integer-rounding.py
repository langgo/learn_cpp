import numpy as np

points = np.linspace(-3, 3, 5)
from_linspace = np.linspace(-3, 3, 5, dtype=np.int16)
truncated = points.astype(np.int16)
rounded = np.rint(points).astype(np.int16)
print(points.tolist())
print(from_linspace.tolist(), truncated.tolist(), rounded.tolist())
