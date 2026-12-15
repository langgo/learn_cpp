import numpy as np

image = np.array([[1, 2, 3], [4, 5, 6]])
rotated = np.rot90(image, k=1, axes=(0, 1))
print(rotated.shape, rotated.tolist())
