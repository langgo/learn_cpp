import numpy as np

rng = np.random.default_rng(7)
buffer = np.empty((4, 3), dtype=np.float32)
result = rng.random(size=buffer.shape, dtype=np.float32, out=buffer)
print(result is buffer, buffer.shape, buffer.dtype)
print(bool(np.all((buffer >= 0) & (buffer < 1))))
