import numpy as np

fixed = np.array(["N", "NW"], dtype="U2")
variable = np.array(["N", "NW"], dtype=np.dtypes.StringDType())
next_code = "SSE"
fixed[1] = next_code
variable[1] = next_code
print(fixed.tolist(), fixed.itemsize)
print(variable.tolist())
