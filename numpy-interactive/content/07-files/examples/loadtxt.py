from io import StringIO

import numpy as np

source = StringIO("morning,evening\n12,18\n15,20\n")
readings = np.loadtxt(source, delimiter=",", skiprows=1, dtype=int)

print(readings.shape)
print(readings.tolist())
