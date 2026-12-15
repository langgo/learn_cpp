import numpy as np

values = np.array([9, 12, 13, 15, 18])
mask = (values >= 12) & (values <= 15)
print(mask.tolist())
print(values[mask].tolist())
