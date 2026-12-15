import numpy as np

values = np.arange(6).reshape(2, 1, 3)
rows = np.squeeze(values, axis=1)
print(values.shape, rows.shape)
print(rows.tolist())
