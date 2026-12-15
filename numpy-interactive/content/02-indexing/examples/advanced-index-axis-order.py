import numpy as np

data = np.arange(120).reshape(3, 2, 4, 5)
rows = np.array([[0], [1]])
cols = np.array([0, 2])
selected = data[:, rows, :, cols]

print(rows.shape, cols.shape)
print(selected.shape)
