import numpy as np

labels = np.array(["ab", "c"])
print(labels.dtype.kind, labels.dtype.itemsize // np.dtype("U1").itemsize)
labels[1] = "north"
print(labels.tolist())
flexible = labels.astype(object)
flexible[1] = "north"
print(flexible.tolist())
