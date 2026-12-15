import numpy as np

from io import StringIO

data = "1,2,3\n"
compact = np.loadtxt(StringIO(data), delimiter=",")
table = np.loadtxt(StringIO(data), delimiter=",", ndmin=2)
print(compact.shape)
print(table.shape)
print(table.tolist())
