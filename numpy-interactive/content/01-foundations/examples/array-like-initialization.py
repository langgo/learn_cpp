import numpy as np

data = np.array([[1, 2], [3, 4]], dtype=np.int32)
buffer = np.zeros_like(data)
print(buffer.shape, buffer.dtype.name)
print(buffer.tolist())
