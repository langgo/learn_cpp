import numpy as np

timestamps = np.array([16777216, 16777217, 16777218], dtype=np.int64)
first = np.float32(timestamps[0])
toward = np.float32(np.inf)
neighbor = np.nextafter(first, toward)
print(neighbor.dtype, int(neighbor))
print(np.diff(timestamps.astype(np.float32)).tolist())
print(np.diff(timestamps).astype(np.float32).tolist())
