import numpy as np

from io import StringIO

text = "2.5,NA\nNA,4.0"
readings = np.genfromtxt(
    StringIO(text), delimiter=",", dtype=float,
    missing_values="NA", filling_values=np.nan,
    loose=False, ndmin=2,
)
print(readings.tolist())
