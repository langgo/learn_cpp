import numpy as np

value = np.array([2**24], dtype=np.float32)
difference = (value + 1) - value
print(np.spacing(value).tolist())
print(difference.dtype.name, difference.tolist())
