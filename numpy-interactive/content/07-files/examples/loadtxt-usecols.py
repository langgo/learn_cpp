import numpy as np

from io import StringIO

text = "id,name,qty\n101,apple,3\n102,pear,5\n"
values = np.loadtxt(StringIO(text), delimiter=",", skiprows=1, usecols=(2, 0), dtype=np.int64, ndmin=2)
print(values.shape)
print(values.tolist())
