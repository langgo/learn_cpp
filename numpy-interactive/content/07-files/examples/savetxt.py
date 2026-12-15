from io import StringIO

import numpy as np

readings = np.array([[1.234, 2.567], [3.143, 4.876]])
buffer = StringIO()
np.savetxt(buffer, readings, delimiter=",", fmt="%.2f")
print(buffer.getvalue(), end="")

buffer.seek(0)
restored = np.loadtxt(buffer, delimiter=",")
print(restored.tolist())
