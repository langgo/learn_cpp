from io import StringIO

import numpy as np

source = StringIO("12,18\n15,\n17,NA\n")
readings = np.genfromtxt(
    source,
    delimiter=",",
    dtype=float,
    missing_values="NA",
    filling_values=np.nan,
)

print(readings.tolist())
print(np.isnan(readings).tolist())
