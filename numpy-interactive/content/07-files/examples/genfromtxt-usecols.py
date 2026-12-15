import numpy as np

from io import StringIO

csv = StringIO("a,b,c\n1,,3\n4,5,6\n")
values = np.genfromtxt(
    csv, delimiter=",", skip_header=1,
    usecols=(1, 2), dtype=np.int64, filling_values=-1,
)
print(values.shape)
print(values.tolist())
