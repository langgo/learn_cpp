import numpy as np

data = np.arange(3)
previous = data[:]
data.flags.writeable = False
later = data[:]

print(data.flags.writeable, previous.flags.writeable, later.flags.writeable)
previous[0] = 9
print(data.tolist())
