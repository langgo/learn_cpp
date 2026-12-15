import numpy as np

rack = np.array([[10, 11, 12], [20, 21, 22]])
rows = np.array([-1, 1, 2])
cols = np.array([-1, 3, 4])
indices = np.ravel_multi_index((rows, cols), rack.shape,
                                mode=("clip", "wrap"), order="C")
print(indices.tolist())
print(rack.ravel(order="C")[indices].tolist())
