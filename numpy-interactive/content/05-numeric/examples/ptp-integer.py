import numpy as np

data = np.array([[-110, 100], [-10, 15]], dtype=np.int8)
spread = np.ptp(data, axis=1)
print(spread.dtype.name, spread.tolist())
