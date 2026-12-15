import numpy as np

from io import BytesIO

stream = BytesIO()
a = np.array([[1, 2], [3, 4]], dtype=np.int16)
b = np.array([0.25, 1.5, -2.0], dtype=np.float32)
np.save(stream, a)
np.save(stream, b)
stream.seek(0)
first = np.load(stream, allow_pickle=False)
second = np.load(stream, allow_pickle=False)
print(first.shape, first.dtype, first.tolist())
print(second.shape, second.dtype, second.tolist())
