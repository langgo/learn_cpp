import numpy as np

from io import StringIO

data = "7,,9\n"
values = np.genfromtxt(StringIO(data), delimiter=",", dtype=int, filling_values=-1, ndmin=2)
print(values.shape)
print(values.tolist())
