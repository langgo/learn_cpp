import numpy as np

image = np.array([[1, 2, 3], [4, 5, 6]])
result = np.pad(image, ((1, 0), (2, 1)), mode="reflect")
print(result.shape)
print(result[0].tolist())
print(result[1, 2])
