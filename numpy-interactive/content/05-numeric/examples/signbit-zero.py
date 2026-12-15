import numpy as np

source = np.array([0.5, -0.0, 16777217.0])
narrow = source.astype(np.float32)
restored = narrow.astype(np.float64)
print((source == restored).tolist())
print(np.signbit(source).tolist())
print(np.signbit(restored).tolist())
