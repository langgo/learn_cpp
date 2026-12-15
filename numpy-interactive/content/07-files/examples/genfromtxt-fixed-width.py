import numpy as np

from io import StringIO

text = "007AB 0125\n042XYZ0030\n"
parsed = np.genfromtxt(StringIO(text), delimiter=(3, 3, 4),
                       usecols=(2, 0), dtype=np.int64)
print(parsed.tolist())
