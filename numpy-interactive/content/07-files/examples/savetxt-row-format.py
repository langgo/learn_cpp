import numpy as np

from io import StringIO

readings = np.array([[1, 2.5], [2, 3.75]])
output = StringIO()
np.savetxt(output, readings, fmt="id=%d / %.1f", delimiter=",")
print(output.getvalue(), end="")
