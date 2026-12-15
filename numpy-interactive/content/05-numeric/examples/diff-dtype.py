import numpy as np

light = np.array([250, 5, 15, 0], dtype=np.uint8)
changes = np.diff(light.astype(np.int16))
print(changes.dtype.name)
print(changes.tolist())
