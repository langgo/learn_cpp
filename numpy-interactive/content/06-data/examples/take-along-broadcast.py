import numpy as np

values = np.array([[100, 200, 300]])
indices = np.array([[1], [0]])
selected = np.take_along_axis(values, indices, axis=1)
print(selected.shape, selected.tolist())
