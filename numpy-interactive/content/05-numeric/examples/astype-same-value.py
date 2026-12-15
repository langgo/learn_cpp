import numpy as np

values = np.array([2.0, -32768.0, 32767.0])
result = values.astype(np.int16, casting="same_value")
print(result.dtype.name, result.tolist())
