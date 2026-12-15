import numpy as np

previous = np.geterr()["over"]

with np.errstate(over="ignore"):
    corrected = np.int8(120) + np.int8(10)

print(int(corrected))
print(np.geterr()["over"] == previous)
