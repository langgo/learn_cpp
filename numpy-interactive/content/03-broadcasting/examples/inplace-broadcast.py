import numpy as np

offset = np.array([10, 20, 30])
readings = np.array([[1, 2, 3], [4, 5, 6]])
offset = offset + readings
print(offset.shape)
print(offset.tolist())
