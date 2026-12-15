import numpy as np

values = np.array([1, 4, 9], dtype=np.int64)
output = np.zeros_like(values, dtype=np.float64)
try:
    np.sqrt(values, out=output)
except TypeError as error:
    print("TypeError", error)
else:
    print(output.dtype.name, output.tolist())
