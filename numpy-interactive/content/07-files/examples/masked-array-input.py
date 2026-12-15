import numpy as np

from io import StringIO

data = np.genfromtxt(StringIO("0,4\n0,\n,\n"), delimiter=",", dtype=float, usemask=True)
count = data.count(axis=1)
mean = data.mean(axis=1)
zero = np.flatnonzero((count > 0) & (mean.filled(np.nan) == 0))
print(count.tolist())
print(mean.tolist())
print(zero.tolist())
