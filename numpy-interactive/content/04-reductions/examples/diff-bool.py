import numpy as np

active = np.array([False, True, True, False])
changed = np.diff(active)
print(changed.dtype.name, changed.tolist())
